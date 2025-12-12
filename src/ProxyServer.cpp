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

#include "ProxyServer.hpp"
#include <iostream>

#ifdef _WIN32
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#endif

#include <string>
#include "../include/Logger.hpp"

ProxyServer::ProxyServer(AppConfig config)
    : config_(std::move(config))
      , api_client_(config_.api.url, config_.api.key, config_.api.timeout) {
}

void ProxyServer::run() {
    httplib::Server svr;

    svr.set_logger([](const httplib::Request& req, const httplib::Response& res) {
        Logger::LogInfo(req.method + " " + req.path + " -> " + std::to_string(res.status));
    });

    svr.Get("/", [](const httplib::Request&, httplib::Response& res) {
        res.set_content("OpenAI Proxy is running", "text/plain");
    });

    svr.Get("/v1/models", [this](const httplib::Request&, httplib::Response& res) {
        handle_models(res);
    });

    svr.Post("/v1/chat/completions", [this](const httplib::Request& req, httplib::Response& res) {
        handle_chat(req, res);
    });

    svr.Post("/chat/completions", [this](const httplib::Request& req, httplib::Response& res) {
        handle_chat(req, res);
    });

    Logger::LogInfo("Starting server on " + config_.server.host + ":" + std::to_string(config_.server.port));
    svr.listen(config_.server.host, config_.server.port);
}

void ProxyServer::handle_models(httplib::Response& res) {
    nlohmann::json models_json = nlohmann::json::array();

    for (const auto& model_name : config_.models.enabled) {
        models_json.push_back({
            {"id", model_name},
            {"object", "model"},
            {
                "created", std::chrono::duration_cast<std::chrono::seconds>(
                    std::chrono::system_clock::now().time_since_epoch()).count()
            },
            {"owned_by", "proxy"}
        });
    }

    json response = {
        {"object", "list"},
        {"data", models_json}
    };

    res.set_content(response.dump(), "application/json");
}

bool ProxyServer::validate_request(const nlohmann::json& req_json, httplib::Response& res) {
    if (!req_json.contains("messages") || !req_json["messages"].is_array() || req_json["messages"].empty()) {
        res.status = 400;
        res.set_content(json{
                            {
                                "error", {
                                    {"message", "Invalid request: messages missing"},
                                    {"type", "invalid_request_error"}
                                }
                            }
                        }.dump(), "application/json");
        return false;
    }
    return true;
}

nlohmann::json ProxyServer::prepare_payload(const nlohmann::json& req_json) {
    nlohmann::json api_payload = req_json;

    api_payload.erase("functions");
    if (api_payload.contains("tool_choice")) {
        api_payload.erase("tool_choice");
    }
    if (api_payload.contains("tools")) {
        api_payload.erase("tools");
    }

    if (!api_payload.contains("stream")) {
        api_payload["stream"] = false;
    }

    return api_payload;
}

void ProxyServer::handle_chat(const httplib::Request& req, httplib::Response& res) {
    try {
        json req_json;
        try {
            req_json = json::parse(req.body);
        }
        catch (const json::parse_error& e) {
            res.status = 400;
            res.set_content(json{
                                {
                                    "error", {
                                        {"message", "Invalid JSON: " + std::string(e.what())},
                                        {"type", "invalid_request_error"}
                                    }
                                }
                            }.dump(), "application/json");
            return;
        }

        if (!validate_request(req_json, res)) {
            return;
        }

        auto api_payload = prepare_payload(req_json);

        bool is_streaming = api_payload.value("stream", false);

        auto [host, path] = api_client_.parse_url();
        auto cli = api_client_.create_client(host);
        auto headers = api_client_.create_headers();

        std::string endpoint_path = path;

        Logger::LogInfo("Request to: " + api_payload.value("model", "unknown"));

        auto api_res = cli.Post(endpoint_path, headers, api_payload.dump(), "application/json");

        if (api_res) {
            if (api_res->has_header("Content-Type") &&
                api_res->get_header_value("Content-Type").find("text/event-stream") != std::string::npos) {
                res.status = api_res->status;
                res.set_header("Content-Type", api_res->get_header_value("Content-Type"));
                if (api_res->has_header("Cache-Control"))
                    res.set_header(
                        "Cache-Control", api_res->get_header_value("Cache-Control"));
                if (api_res->has_header("Connection"))
                    res.set_header("Connection",
                                   api_res->get_header_value("Connection"));
                res.body = api_res->body;

                Logger::LogInfo("Forwarded SSE response with status " + std::to_string(api_res->status));
            }
            else {
                res.status = api_res->status;
                res.set_content(api_res->body, "application/json");

                Logger::LogInfo("Forwarded JSON response with status " + std::to_string(api_res->status));
            }
        }
        else {
            res.status = 500;
            res.set_content(json{
                                {
                                    "error", {
                                        {"message", "Connection failed"},
                                        {"type", "api_error"}
                                    }
                                }
                            }.dump(), "application/json");

            Logger::LogError("Failed to connect to API");
        }
    }
    catch (const std::exception& e) {
        Logger::LogError("Error: " + std::string(e.what()));
        res.status = 500;
        res.set_content(json{
                            {
                                "error", {
                                    {"message", "Internal error"},
                                    {"type", "internal_error"}
                                }
                            }
                        }.dump(), "application/json");
    }
}
