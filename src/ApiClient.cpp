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

#include "ApiClient.hpp"
#include <httplib.h>
#include <stdexcept>
#include <string>

ApiClient::ApiClient(std::string base_url, std::string api_key, int timeout)
    : base_url_(std::move(base_url))
      , api_key_(std::move(api_key))
      , timeout_(timeout) {
}

std::pair<std::string, std::string> ApiClient::parse_url() {
    // Accept both HTTP and HTTPS
    if (!base_url_.starts_with("http://") && !base_url_.starts_with("https://")) {
        throw std::runtime_error("URL must start with http:// or https://");
    }

    bool is_https = base_url_.starts_with("https://");
    int prefix_length = is_https ? 8 : 7; // "https://" or "http://"
    std::string rest = base_url_.substr(prefix_length);
    size_t slash_pos = rest.find('/');
    std::string host = (slash_pos == std::string::npos) ? rest : rest.substr(0, slash_pos);
    std::string path = (slash_pos == std::string::npos) ? "/" : rest.substr(slash_pos);

    return {host, path};
}

httplib::Client ApiClient::create_client(const std::string& host) {
    // Use HTTPS if URL starts with https://, otherwise use HTTP
    std::string protocol = (base_url_.starts_with("https://")) ? "https://" : "http://";
    httplib::Client cli(protocol + host);
    cli.set_read_timeout(timeout_, 0);
    cli.set_write_timeout(timeout_, 0);
    cli.set_connection_timeout(15, 0);
    cli.set_follow_location(true);

    // Configure OpenSSL certificates for HTTPS
    if (protocol == "https://") {
        cli.enable_server_certificate_verification(true);
    }

    return cli;
}

httplib::Headers ApiClient::create_headers() {
    httplib::Headers headers;
    headers.emplace("Content-Type", "application/json");
    headers.emplace("Authorization", "Bearer " + api_key_);
    headers.emplace("User-Agent", "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36");
    headers.emplace("Accept", "application/json");
    return headers;
}
