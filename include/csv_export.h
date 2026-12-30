#pragma once

#include <string>
#include "conetime.h"

namespace conetime {

[[nodiscard]] bool append_csv(const std::string& path, const ConeTime& session);

// Rows in the file that started today (local time)
[[nodiscard]] int count_today(const std::string& path);

}
