/// @file Json.h
/// Declarative mapping between structures and JSON (Visitor pattern).
///
/// A structure lists its fields once in a static `describe(visitor, self)`
/// function. JsonWriter and JsonReader visit the same list, so both directions
/// always agree. Unknown fields are ignored and missing ones keep their default.
#pragma once

#include <QDateTime>
#include <QJsonArray>
#include <QJsonObject>
#include <QMap>
#include <QStringList>

#include <algorithm>
#include <array>
#include <type_traits>

namespace netguard {

/// Text form of an enumeration. Specializations provide `names`, in the order
/// of the enumerators, which must start at 0 and be contiguous.
template <typename E> struct EnumNames;

template <typename E> [[nodiscard]] QString enumName(E value)
{
    const auto index = static_cast<std::size_t>(value);
    const auto& names = EnumNames<E>::names;
    return QString::fromLatin1(index < names.size() ? names[index] : names[0]);
}

/// Reads an enumerator. An unknown name gives `fallback`.
template <typename E> [[nodiscard]] E enumValue(const QString& name, E fallback = E{})
{
    const auto& names = EnumNames<E>::names;
    const auto found = std::ranges::find_if(
        names, [&](const char* candidate) { return name == QLatin1String(candidate); });
    return found == names.end() ? fallback : static_cast<E>(found - names.begin());
}

template <typename T> [[nodiscard]] QJsonObject toJson(const T& value);
template <typename T> [[nodiscard]] T fromJson(const QJsonObject& json);

namespace detail {

template <typename T> struct IsList : std::false_type
{
};
template <typename T> struct IsList<QList<T>> : std::bool_constant<!std::is_same_v<T, QString>>
{
};

template <typename T> [[nodiscard]] QJsonValue write(const T& value)
{
    if constexpr (std::is_enum_v<T>) {
        return enumName(value);
    } else if constexpr (std::is_same_v<T, QDateTime>) {
        return value.isValid() ? value.toUTC().toString(Qt::ISODateWithMs) : QString();
    } else if constexpr (std::is_same_v<T, bool> || std::is_same_v<T, QString> ||
                         std::is_same_v<T, QJsonObject> || std::is_same_v<T, QJsonArray>) {
        return value;
    } else if constexpr (std::is_arithmetic_v<T>) {
        return static_cast<double>(value);
    } else if constexpr (std::is_same_v<T, QStringList>) {
        return QJsonArray::fromStringList(value);
    } else if constexpr (std::is_same_v<T, QMap<QString, QString>>) {
        QJsonObject object;
        for (auto it = value.cbegin(); it != value.cend(); ++it) {
            object.insert(it.key(), it.value());
        }
        return object;
    } else if constexpr (IsList<T>::value) {
        QJsonArray array;
        for (const auto& item : value) {
            array.append(write(item));
        }
        return array;
    } else {
        return toJson(value);
    }
}

template <typename T> void read(const QJsonValue& json, T& value)
{
    if constexpr (std::is_enum_v<T>) {
        value = enumValue<T>(json.toString(), value);
    } else if constexpr (std::is_same_v<T, QDateTime>) {
        value = QDateTime::fromString(json.toString(), Qt::ISODateWithMs).toLocalTime();
    } else if constexpr (std::is_same_v<T, bool>) {
        value = json.toBool(value);
    } else if constexpr (std::is_same_v<T, QString>) {
        value = json.toString();
    } else if constexpr (std::is_same_v<T, QJsonObject>) {
        value = json.toObject();
    } else if constexpr (std::is_same_v<T, QJsonArray>) {
        value = json.toArray();
    } else if constexpr (std::is_arithmetic_v<T>) {
        // An out-of-range conversion from double is undefined behavior.
        const double number = json.toDouble(static_cast<double>(value));
        constexpr double limit = 9007199254740992.0; // 2^53, exact in a double.
        value = static_cast<T>(std::clamp(number, std::is_signed_v<T> ? -limit : 0.0, limit));
    } else if constexpr (std::is_same_v<T, QStringList>) {
        value.clear();
        for (const auto& item : json.toArray()) {
            value.append(item.toString());
        }
    } else if constexpr (std::is_same_v<T, QMap<QString, QString>>) {
        value.clear();
        const auto object = json.toObject();
        for (auto it = object.begin(); it != object.end(); ++it) {
            value.insert(it.key(), it.value().toString());
        }
    } else if constexpr (IsList<T>::value) {
        value.clear();
        for (const auto& item : json.toArray()) {
            typename T::value_type element{};
            read(item, element);
            value.append(std::move(element));
        }
    } else {
        value = fromJson<T>(json.toObject());
    }
}

} // namespace detail

template <typename T> QJsonObject toJson(const T& value)
{
    QJsonObject object;
    T::describe(
        [&](const char* name, const auto& field) {
            object.insert(QLatin1String(name), detail::write(field));
        },
        value);
    return object;
}

template <typename T> T fromJson(const QJsonObject& json)
{
    T value{};
    T::describe(
        [&](const char* name, auto& field) {
            const auto it = json.constFind(QLatin1String(name));
            if (it != json.constEnd()) {
                detail::read(*it, field);
            }
        },
        value);
    return value;
}

/// Converts a list of described structures.
/// Reads an array of structures. Anything else gives an empty list.
template <typename T> [[nodiscard]] QList<T> listFromJson(const QJsonValue& value)
{
    QList<T> list;
    const auto items = value.toArray();
    for (const auto& item : items) {
        list.append(fromJson<T>(item.toObject()));
    }
    return list;
}

template <typename T> [[nodiscard]] QJsonArray toJsonArray(const QList<T>& values)
{
    return detail::write(values).toArray();
}
template <typename T> [[nodiscard]] QList<T> fromJsonArray(const QJsonArray& json)
{
    QList<T> values;
    detail::read(QJsonValue(json), values);
    return values;
}

} // namespace netguard
