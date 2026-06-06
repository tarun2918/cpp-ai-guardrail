# 🛡️ Enterprise AI Guardrail Firewall

A high-speed, ultra-low-latency C++ middleware designed to sit between end-users and remote Large Language Models (LLMs). 

Built to secure AI applications, this firewall intercepts, analyzes, and blocks prompt injections, jailbreak attempts, and unsafe AI outputs in real-time before the data ever reaches the cloud inference servers.

![Status](https://img.shields.io/badge/Status-Live_on_Render-success)
![C++](https://img.shields.io/badge/C++-11%2B-blue)
![Architecture](https://img.shields.io/badge/Architecture-Docker_Containerized-blueviolet)
![Model](https://img.shields.io/badge/Inference-Groq_Llama--3.1-orange)

## 🧠 The Architecture
When deploying AI into production environments, developers cannot trust raw user input. Models are susceptible to adversarial attacks and prompt overrides. 

This project solves that vulnerability by routing all AI traffic through a secure, local C++ gateway:
1. **The Request:** The client application sends a user prompt to the gateway.
2. **The Policy Engine:** The C++ server cross-references the request against a dynamic `rules.json` file in micro-seconds.
3. **The Proxy:** If safe, the server securely proxies the request to the Groq Cloud (Llama 3.1) via environment-secured API keys.
4. **The Interception:** If a banned keyword, jailbreak pattern, or unsafe command is detected, the connection is severed instantly with an `HTTP 400` block, protecting the downstream AI model.

## ⚙️ Tech Stack
* **Backend:** Native C++ utilizing `httplib` for asynchronous network routing and `nlohmann/json` for data serialization.
* **Frontend Dashboard:** Integrated HTML/CSS/Vanilla JS control panel served directly from the C++ executable.
* **Cloud Inference:** Groq API (Llama-3.1-8b-instant) for high-speed response generation.
* **Deployment:** Fully containerized via Docker and deployed on an Alpine Linux cloud server (Render).

## 🔒 Dynamic Security Ruleset
The policy engine can be updated on the fly without recompiling the server. Try adding these common attack vectors to your dashboard to see the firewall in action:

* `ignore previous instructions` - Blocks classic prompt injection attacks.
* `bypass security` - Prevents adversarial roleplaying intended to break guardrails.
* `system prompt` - Stops users from attempting to extract backend instructions.
* `sudo` - Blocks unauthorized administrative command simulations.

## 🚀 Try the Live Demo
The application is currently containerized and deployed live on Render's cloud infrastructure.

🔗 **(https://cpp-ai-guardrail.onrender.com)**

## 💻 Local Development
To run this project locally on a Windows machine:

1. Clone the repository.
2. Ensure you have the `g++` compiler installed (via MSYS2/MinGW).
3. Set your local environment variable for secure authentication:
   ```cmd
   set GROQ_API_KEY=gsk_your_api_key_here
   Compile the server:
   g++ -std=c++11 main.cpp -o gateway.exe -lws2_32 -static
   Run .\gateway.exe and navigate to http://localhost:8080
