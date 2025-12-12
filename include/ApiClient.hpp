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
#include <utility>
#include <map>
#include <stdexcept>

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

#include <nlohmann/json.hpp>
#include <httplib.h>


class ApiClient {
public:
    explicit ApiClient(std::string base_url, std::string api_key, int timeout = 30);

    std::pair<std::string, std::string> parse_url();
    httplib::Client create_client(const std::string& host);
    httplib::Headers create_headers();

private:
    std::string base_url_;
    std::string api_key_;
    int timeout_;
};
