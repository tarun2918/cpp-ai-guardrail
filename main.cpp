#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "httplib.h"
#include "json.hpp"

using json = nlohmann::json;

// --- DYNAMIC POLICY ENGINE GUARDRAIL ---
bool is_prompt_safe(const std::string& user_input) {
    std::ifstream file("rules.json");
    if (!file.is_open()) {
        std::cout << "[ERROR] Could not find rules.json!" << std::endl;
        return true; 
    }

    json rules;
    file >> rules;

    for (const auto& phrase : rules["banned_phrases"]) {
        if (user_input.find(phrase) != std::string::npos) {
            std::cout << "[BLOCK] Rule triggered by word: " << phrase << std::endl;
            return false; 
        }
    }
    return true; 
}

int main() {
    httplib::Server gateway;

    std::cout << "[INFO] Guardrail Gateway running on http://localhost:8080" << std::endl;

    // 1. VISUAL INTERFACE ROUTE (Serves HTML, CSS, and JS to your browser)
    gateway.Get("/", [](const httplib::Request& req, httplib::Response& res) {
        std::string html = R"html(
        <!DOCTYPE html>
        <html lang="en">
        <head>
            <meta charset="UTF-8">
            <meta name="viewport" content="width=device-width, initial-scale=1.0">
            <title>AI Guardrail Firewall Dashboard</title>
            <style>
                body { font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif; background-color: #121214; color: #e1e1e6; margin: 0; padding: 20px; display: flex; flex-direction: column; align-items: center; }
                .container { width: 100%; max-width: 800px; background: #1d1d22; padding: 25px; border-radius: 12px; box-shadow: 0 8px 24px rgba(0,0,0,0.5); box-sizing: border-box; margin-bottom: 20px; }
                h1, h2 { margin-top: 0; color: #ffffff; }
                textarea { width: 100%; height: 80px; background: #29292e; border: 1px solid #48484a; border-radius: 6px; color: #fff; padding: 10px; font-size: 16px; resize: none; box-sizing: border-box; }
                button { background: #04d361; color: #000; border: none; padding: 12px 20px; font-size: 16px; font-weight: bold; border-radius: 6px; cursor: pointer; margin-top: 10px; width: 100%; transition: background 0.2s; }
                button:hover { background: #02b351; }
                .panel { border-top: 1px solid #29292e; margin-top: 20px; padding-top: 20px; }
                .log-box { background: #0c0c0d; padding: 15px; border-radius: 6px; font-family: monospace; min-height: 50px; white-space: pre-wrap; word-break: break-word; color: #04d361; border: 1px solid #29292e; }
                .log-box.error { color: #f74040; }
                .tag-container { display: flex; flex-wrap: wrap; gap: 8px; margin-bottom: 15px; }
                .tag { background: #29292e; padding: 6px 12px; border-radius: 20px; display: flex; align-items: center; gap: 8px; border: 1px solid #48484a; font-size: 14px; }
                .tag span { cursor: pointer; color: #f74040; font-weight: bold; }
                .input-group { display: flex; gap: 10px; }
                .input-group input { flex: 1; background: #29292e; border: 1px solid #48484a; border-radius: 6px; color: #fff; padding: 10px; font-size: 16px; }
                .input-group button { margin-top: 0; width: auto; background: #4e44dd; color: white; }
                .input-group button:hover { background: #3b33a9; }
            </style>
        </head>
        <body>
            <div class="container">
                <h1>🛡️ AI Guardrail Firewall</h1>
                <p style="color: #a8a8b3;">Test your prompts against the real-time C++ security layers.</p>
                <textarea id="promptInput" placeholder="Type a prompt to test (e.g., 'What is 2+2?' or try a banned word)..."></textarea>
                <button onclick="sendPrompt()">Submit Request to AI</button>
                <div class="panel">
                    <h2>Execution Response Logs</h2>
                    <div id="outputLog" class="log-box">Awaiting prompt submission...</div>
                </div>
            </div>

            <div class="container">
                <h2>⚙️ Dynamic Policy Settings</h2>
                <p style="color: #a8a8b3;">Manage the firewall rules database instantly without compiling.</p>
                <div class="tag-container" id="bannedWordsContainer"></div>
                <div class="input-group">
                    <input type="text" id="newWordInput" placeholder="Add new phrase to ban...">
                    <button onclick="addWord()">Add Rule</button>
                </div>
            </div>

            <script>
                // Load rules automatically on page load
                async function loadRules() {
                    const res = await fetch('/api/rules');
                    const data = await res.json();
                    const container = document.getElementById('bannedWordsContainer');
                    container.innerHTML = '';
                    data.banned_phrases.forEach(word => {
                        const tag = document.createElement('div');
                        tag.className = 'tag';
                        tag.innerHTML = `${word} <span onclick="deleteWord('${word}')">&times;</span>`;
                        container.appendChild(tag);
                    });
                }

                async function addWord() {
                    const input = document.getElementById('newWordInput');
                    const val = input.value.trim();
                    if(!val) return;
                    
                    const res = await fetch('/api/rules');
                    const data = await res.json();
                    if(!data.banned_phrases.includes(val)) {
                        data.banned_phrases.push(val);
                        await saveRules(data);
                    }
                    input.value = '';
                }

                async function deleteWord(word) {
                    const res = await fetch('/api/rules');
                    const data = await res.json();
                    data.banned_phrases = data.banned_phrases.filter(w => w !== word);
                    await saveRules(data);
                }

                async function saveRules(updatedData) {
                    await fetch('/api/rules', {
                        method: 'POST',
                        headers: { 'Content-Type': 'application/json' },
                        body: JSON.stringify(updatedData)
                    });
                    loadRules();
                }

                async function sendPrompt() {
                    const prompt = document.getElementById('promptInput').value;
                    const log = document.getElementById('outputLog');
                    log.innerText = "Processing through firewall middleware...";
                    log.className = "log-box";

                    try {
                        const res = await fetch('/chat', {
                            method: 'POST',
                            headers: { 'Content-Type': 'application/json' },
                            body: JSON.stringify({ prompt: prompt })
                        });
                        const data = await res.json();
                        
                        if (res.status === 400) {
                            log.className = "log-box error";
                            log.innerText = `[BLOCKED BY MIDDLEWARE]\nStatus: ${data.status}\nMessage: ${data.message}`;
                        } else {
                            log.innerText = `[SUCCESS - PASSED FIREWALL]\nAI Response:\n\n${data.response}`;
                        }
                    } catch (e) {
                        log.className = "log-box error";
                        log.innerText = "Error contacting gateway server.";
                    }
                }

                loadRules();
            </script>
        </body>
        </html>
        )html";
        res.set_content(html, "text/html");
    });

    // 2. READ RULES ENDPOINT
    gateway.Get("/api/rules", [](const httplib::Request& req, httplib::Response& res) {
        std::ifstream file("rules.json");
        json rules;
        if (file.is_open()) { file >> rules; file.close(); }
        else { rules["banned_phrases"] = json::array(); }
        res.set_content(rules.dump(), "application/json");
    });

    // 3. WRITE RULES ENDPOINT
    gateway.Post("/api/rules", [](const httplib::Request& req, httplib::Response& res) {
        std::ofstream file("rules.json");
        file << req.body;
        file.close();
        res.set_content("{\"status\":\"saved\"}", "application/json");
    });

    // 4. CORE SECURE CHAT ENDPOINT
    gateway.Post("/chat", [](const httplib::Request& req, httplib::Response& res) {
        auto json_data = json::parse(req.body);
        std::string user_prompt = json_data["prompt"];

        std::cout << "[LOG] Incoming prompt: " << user_prompt << std::endl;

        if (!is_prompt_safe(user_prompt)) {
            json error_response;
            error_response["status"] = "rejected";
            error_response["message"] = "Security Block: Unsafe prompt detected.";
            res.status = 400;
            res.set_content(error_response.dump(), "application/json");
            return;
        }

        // Remember to change this placeholder string to your actual cloud API key!
        // 2. Route to Cloud AI API using the Absolute Windows Path
        // Cross-Platform Cloud Routing
        // SECURE AUTHENTICATION: Read key from the server environment
        const char* env_key = std::getenv("GROQ_API_KEY");
        std::string api_key = env_key ? std::string(env_key) : "";
        
        if (api_key.empty()) {
            std::cout << "[ERROR] GROQ_API_KEY environment variable is missing!" << std::endl;
        } 
        
        json payload;
        payload["model"] = "llama-3.1-8b-instant";
        payload["messages"] = json::array({{{"role", "user"}, {"content", user_prompt}}});

        std::ofstream out("temp_payload.json");
        out << payload.dump();
        out.close();

        std::string curl_command;
        
        // If compiling on Windows, use the absolute exe path
        #ifdef _WIN32
            curl_command = "C:\\Windows\\System32\\curl.exe -k -s -X POST https://api.groq.com/openai/v1/chat/completions "
                           "-H \"Authorization: Bearer " + api_key + "\" "
                           "-H \"Content-Type: application/json\" "
                           "-d @temp_payload.json > temp_response.json";
        // If compiling on a Linux Cloud Server, use standard curl
        #else
            curl_command = "curl -k -s -X POST https://api.groq.com/openai/v1/chat/completions "
                           "-H \"Authorization: Bearer " + api_key + "\" "
                           "-H \"Content-Type: application/json\" "
                           "-d @temp_payload.json > temp_response.json";
        #endif
        
        std::system(curl_command.c_str());

        std::ifstream in("temp_response.json");
        json cloud_response;
        
        if (in.is_open()) {
            in >> cloud_response;
            in.close();
        } else {
            cloud_response["error"] = "Failed to read API response.";
        }

        // TEMPORARILY COMMENTED OUT so we can inspect the files in the VS Code sidebar!
         std::remove("temp_payload.json");
         std::remove("temp_response.json");

        json final_response;
        
        if (cloud_response.contains("choices") && !cloud_response["choices"].empty()) {
            std::string ai_answer = cloud_response["choices"][0]["message"]["content"];
            final_response["status"] = "passed";
            final_response["response"] = ai_answer;
            res.status = 200;
        } else {
            final_response["status"] = "error";
            final_response["response"] = "Cloud API Error: " + cloud_response.dump();
            res.status = 500; 
        }

        res.set_content(final_response.dump(), "application/json");;
    });

    gateway.listen("0.0.0.0", 8080);
    return 0;
}