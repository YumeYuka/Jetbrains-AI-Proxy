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

#include "../include/Config.hpp"
#include "../include/ProxyServer.hpp"
#include "../include/Logger.hpp"
#include <iostream>

int main(int argc, char** argv) {
    try {
        Logger::LogInfo("Starting OpenAI Proxy Server");

        std::string config_file = "config.json";

        for (int i = 1; i < argc; i++) {
            config_file = argv[i];
        }

        Logger::LogInfo("Loading configuration from: " + config_file);
        AppConfig config = AppConfig::load(config_file);

        ProxyServer service(config);
        service.run();
    }
    catch (const std::exception& e) {
        Logger::LogError("Fatal error: " + std::string(e.what()));
        return 1;
    }

    return 0;
}