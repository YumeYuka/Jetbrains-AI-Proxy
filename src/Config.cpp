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

#include "Config.hpp"
#include <nlohmann/json.hpp>
#include <fstream>
#include <stdexcept>

using json = nlohmann::json;


AppConfig AppConfig::load(const std::string& path) {
    std::ifstream f(path);
    if (!f.is_open()) {
        throw std::runtime_error("Cannot open config file: " + path);
    }

    json j;
    f >> j;

    AppConfig config;
    config.server.host = j["server"].value("host", "0.0.0.0");
    config.server.port = j["server"].value("port", 11434);

    if (!j.contains("api") || !j["api"].contains("url")) {
        throw std::runtime_error("Missing required api.url in config");
    }
    if (!j.contains("api") || !j["api"].contains("key")) {
        throw std::runtime_error("Missing required api.key in config");
    }

    config.api.url = j["api"]["url"];
    config.api.key = j["api"]["key"];
    config.api.timeout = j["api"].value("timeout", 30);


    if (!j.contains("models") || !j["models"].contains("enabled")) {
        throw std::runtime_error("Missing required models.enabled in config");
    }

    if (!j.contains("mock_responses")) {
        throw std::runtime_error("Missing required mock_responses in config");
    }

    config.models.enabled = j["models"]["enabled"].get<std::vector<std::string>>();

    config.mock_responses = j["mock_responses"].get<std::map<std::string, std::string>>();


    return config;
}
