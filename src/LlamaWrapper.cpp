#include "LlamaWrapper.h"
#include "llama.h"
#include <iostream>
#include <vector>
#include <string>

LlamaWrapper::LlamaWrapper() {
    llama_backend_init();
    std::cout << "[AI] Llama backend initialized." << std::endl;
}

LlamaWrapper::~LlamaWrapper() {
    if (ctx) llama_free(ctx);
    if (model) llama_free_model(model);
    llama_backend_free();
}

bool LlamaWrapper::loadModel(const std::string& modelPath) {
    auto mparams = llama_model_default_params();
    
    mparams.n_gpu_layers = 99; 

    model = llama_load_model_from_file(modelPath.c_str(), mparams);
    if (!model) {
        std::cerr << "[ERROR] Failed to load model: " << modelPath << std::endl;
        return false;
    }

    auto cparams = llama_context_default_params();
    cparams.n_ctx = 2048; // Size of the context window
    
    ctx = llama_new_context_with_model(model, cparams);
    if (!ctx) {
        std::cerr << "[ERROR] Failed to create context" << std::endl;
        return false;
    }

    std::cout << "[AI] Model loaded successfully on GPU!" << std::endl;
    return true;
}

std::string LlamaWrapper::generateResponse(const std::string& userText) {
    if (!model || !ctx) return "Error: Model not loaded.";

    llama_memory_seq_rm(llama_get_memory(ctx), 0, -1, -1);

    const struct llama_vocab * vocab = llama_model_get_vocab(model);

    std::string prompt = "<|im_start|>user\n" + userText + "<|im_end|>\n<|im_start|>assistant\n";
    
    std::vector<llama_token> tokens;
    tokens.resize(prompt.length() + 3);
    int n_tokens = llama_tokenize(vocab, prompt.c_str(), prompt.length(), tokens.data(), tokens.size(), true, true);
    if (n_tokens < 0) {
        tokens.resize(-n_tokens);
        n_tokens = llama_tokenize(vocab, prompt.c_str(), prompt.length(), tokens.data(), tokens.size(), true, true);
    }
    tokens.resize(n_tokens);

    llama_batch batch = llama_batch_init(tokens.size(), 0, 1);
    for (int i = 0; i < (int)tokens.size(); i++) {
        batch.token[i]  = tokens[i];
        batch.pos[i]    = i;
        batch.n_seq_id[i] = 1;
        batch.seq_id[i][0] = 0;
        batch.logits[i] = (i == (int)tokens.size() - 1);
    }
    batch.n_tokens = tokens.size();

    if (llama_decode(ctx, batch) != 0) {
        llama_batch_free(batch);
        return "Error during decoding.";
    }

    std::string response = "";
    int n_vocab = llama_vocab_n_tokens(vocab);

    for (int i = 0; i < 100; i++) {
        auto * logits = llama_get_logits_ith(ctx, batch.n_tokens - 1);
        
        llama_token curr_token = 0;
        float max_logit = -1e10;
        for (int id = 0; id < n_vocab; id++) {
            if (logits[id] > max_logit) {
                max_logit = logits[id];
                curr_token = id;
            }
        }

        if (llama_vocab_is_eog(vocab, curr_token)) break;

        char buf[256];
        int n = llama_token_to_piece(vocab, curr_token, buf, sizeof(buf), 0, true);
        if (n > 0) response += std::string(buf, n);

        batch.token[0]  = curr_token;
        batch.pos[0]    = n_tokens + i;
        batch.n_tokens  = 1;
        batch.logits[0] = true;

        if (llama_decode(ctx, batch) != 0) break;
    }

    llama_batch_free(batch);
    return response;
}