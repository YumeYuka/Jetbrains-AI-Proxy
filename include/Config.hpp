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
#include <vector>
#include <map>

#include "Logger.hpp"

struct ServerConfig {
    std::string host;
    int port;
};

struct ApiConfig {
    std::string url;
    std::string key;
    int timeout;
};

struct ModelsConfig {
    std::vector<std::string> enabled;
};

struct AppConfig {
    ServerConfig server;
    ApiConfig api;
    ModelsConfig models;
    std::map<std::string, std::string> mock_responses;

    static AppConfig load(const std::string& path);
};
