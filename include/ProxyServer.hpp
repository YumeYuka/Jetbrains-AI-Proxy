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
#include <map>
#include <vector>

// Windows specific headers - 防止宏冲突
#ifdef _WIN32
#pragma push_macro("ERROR")
#undef ERROR
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#pragma pop_macro("ERROR")
#endif

#ifndef CPPHTTPLIB_OPENSSL_SUPPORT
#define CPPHTTPLIB_OPENSSL_SUPPORT
#endif

#include "Config.hpp"
#include "ApiClient.hpp"
#include <httplib.h>
#include <nlohmann/json.hpp>

class ProxyServer {
public:
    explicit ProxyServer(AppConfig config);

    void run();

private:
    AppConfig config_;
    ApiClient api_client_;
    using json = nlohmann::json;


    void handle_chat(const httplib::Request& req, httplib::Response& res);


    void handle_models(httplib::Response& res);


    bool validate_request(const json& req_json, httplib::Response& res);


    json prepare_payload(const json& req_json);
};
