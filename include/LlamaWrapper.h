#ifndef LLAMAWRAPPER_H

#define LLAMAWRAPPER_H



#include <string>

#include <vector>



struct llama_model;

struct llama_context;



class LlamaWrapper {

public:

    LlamaWrapper();

    ~LlamaWrapper();
    bool loadModel(const std::string& modelPath);

    std::string generateResponse(const std::string& prompt);
private:

    llama_model* model = nullptr;

    llama_context* ctx = nullptr;



    int n_ctx = 2048;      // Size of the context window

    int n_predict = 128;   // Count of tokens to predict

};



#endif // LLAMAWRAPPER_H