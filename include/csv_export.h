#pragma once

#include <string>
#include "conetime.h"

namespace conetime {

[[nodiscard]] bool append_csv(const std::string& path, const ConeTime& session);

}
