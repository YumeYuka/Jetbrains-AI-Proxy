// This file is part of Jetbrains-AI-Proxy.
//
// Jetbrains-AI-Proxy is free software: you can redistribute it and/or modify
// it under the terms of the GNU Affero General Public License as
// published by the Free Software Foundation, either version 3 of the
// License.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
// GNU Affero General Public License for more details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program. If not, see <https://www.gnu.org/licenses/>.
//
// Copyright (c) YumeYuka Copyright (c) 2025.

#pragma once

#include <string>
#include <chrono>
#include <iostream>
#include <iomanip>
#include <sstream>

class Logger {
public:
    enum class Level { INFO, ERROR };

    static void LogInfo(const std::string& message) {
        Log(Level::INFO, message);
    }

    static void LogError(const std::string& message) {
        Log(Level::ERROR, message);
    }

private:
    static void Log(Level level, const std::string& message) {
        auto now = std::chrono::system_clock::now();
        auto time_t = std::chrono::system_clock::to_time_t(now);
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch()) % 1000;

        std::tm tm_struct = *std::localtime(&time_t);

        std::ostringstream oss;
        oss << std::put_time(&tm_struct, "%m-%d %H:%M:%S");
        oss << '.' << std::setfill('0') << std::setw(3) << ms.count() << ' ';

        if (level == Level::INFO) {
            oss << "[I] ";
        }
        else {
            oss << "[E] ";
        }

        oss << message;

        std::cout << oss.str() << std::endl;
    }
};
