# Jetbrains-AI-Proxy

A high-performance proxy server for converting OpenAI-compatible API endpoints for JetBrains AI services.


## Quick Start

- Clone project
    ```bash
    git clone https://github.com/YumeYua/Jetbrains-AI-Proxy.git && cd Jetbrains-AI-Proxy
    ````

* Synchronization submodule

    ```bash
    git submodule update --init --recursive
    ```

* Configure build

    ```bash
    cmake -B build -DCMAKE_BUILD_TYPE=Release
    ```
  
* Compile

    ```bash
    cmake --build build --config Release
    ```

## Run

```bash
./Jetbrains-AI-Proxy
```

## Configuration

```json
{
  "server": {
    "host": "127.0.0.1",
    "port": 5795
  },
  "api": {
    "url": "https://api.siliconflow.cn/v1/chat/completions",
    "key": "sk-xxx",
    "timeout": 30
  },
  "models": {
    "enabled": [
      "Qwen/Qwen2-7B-Instruct",
      "Pro/Qwen/Qwen2.5-Coder-7B-Instruct",
      "Qwen/Qwen2.5-7B-Instruct",
      "Pro/Qwen/Qwen2.5-7B-Instruct"
    ]
  },
  "mock_responses": {
    "What is the capital of France?": "The capital of France is Paris.",
    "Tell me about AI.": "AI is the simulation of human intelligence in machines, enabling tasks like reasoning and learning.",
    "Hello": "Hi! How can I assist you today?"
  }
}
```