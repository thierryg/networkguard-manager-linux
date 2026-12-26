/// @file FlowRows.h
/// Table of refused flows, shared by the dashboard and the traffic page.
#pragma once

#include "core/Types.h"
#include "gui/widgets/DataTable.h"

namespace netguard {

[[nodiscard]] DataTable* createFlowTable();
[[nodiscard]] QList<Row> flowRows(const QList<BlockedFlow>& flows);
/// "SSH (22)" or "ICMP".
[[nodiscard]] QString serviceText(const Endpoints& ends, const QString& application = {});

} // namespace netguard
