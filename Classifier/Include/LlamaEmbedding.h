#pragma once

#ifdef UCS_USE_LLAMA

struct llama_model;
struct llama_context;
struct llama_vocab;

bool llama_embed_text(struct llama_model* model, struct llama_context* ctx,
                     const struct llama_vocab* vocab, const char* text,
                     float* out, int n_embd);

#endif
