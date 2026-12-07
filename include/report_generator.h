
#ifndef REPORT_GENERATOR_H
#define REPORT_GENERATOR_H

#include <vector>
#include <string>
#include "inventory_manager.h"

bool generateInventoryReport(
    const std::vector<InventoryResult>& results,
    const std::string& filename
);

#endif
