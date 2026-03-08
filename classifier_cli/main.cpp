#include "UcsClassifier.h"
#include "FilenameBuilder.h"
#include "EmbeddingIndex.h"
#include "FilenameNormalizer.h"
#include <iostream>
#include <string>
#include <vector>
#include <filesystem>

int main(int argc, char* argv[]) {
    std::string modeStr = "v3";
    std::string filename;
    std::string embeddingModelPath;
    std::string slmModelPath;
    bool buildIndex = false;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--mode" && i + 1 < argc) {
            modeStr = argv[++i];
        } else if (arg == "--embedding-model" && i + 1 < argc) {
            embeddingModelPath = argv[++i];
        } else if (arg == "--slm-model" && i + 1 < argc) {
            slmModelPath = argv[++i];
        } else if (arg == "--build-index") {
            buildIndex = true;
        } else if (arg[0] != '-') {
            filename = arg;
            break;
        }
    }

    auto getDataDir = [argv]() -> std::string {
        std::filesystem::path exeDir = std::filesystem::path(argv[0]).parent_path();
        std::vector<std::filesystem::path> candidates = {
            exeDir / "Classifier" / "Data",
            exeDir / ".." / "Classifier" / "Data",
            exeDir / ".." / ".." / "Classifier" / "Data",
            exeDir / ".." / ".." / ".." / "Classifier" / "Data",
        };
        for (const auto& p : candidates) {
            std::filesystem::path can = std::filesystem::absolute(p);
            if (std::filesystem::exists(can)) return can.string();
        }
        return (exeDir / ".." / ".." / "Classifier" / "Data").lexically_normal().string();
    };

    if (buildIndex) {
        std::string dataDir = getDataDir();
        std::string csvPath = dataDir + "/UCS v8.2.1 - UCS v8.2.1.csv";
        std::string outPath = dataDir + "/ucs_embeddings.bin";
        if (embeddingModelPath.empty()) {
            embeddingModelPath = dataDir + "/all-MiniLM-L6-v2-Q8_0.gguf";
        }

        EmbeddingIndex idx;
        if (idx.BuildFromCsv(csvPath, outPath, embeddingModelPath)) {
            std::cout << "Embedding index built: " << outPath << std::endl;
            return 0;
        }
        std::cerr << "Failed to build index. Ensure CSV exists at: " << csvPath << std::endl;
        return 1;
    }

    if (filename.empty()) {
        std::cerr << "Usage: classifier_cli [--mode v1|v2|v3] [--embedding-model <path>] [--slm-model <path>] [--build-index] \"filename.wav\"\n";
        std::cerr << "  --build-index       Generate ucs_embeddings.bin from CSV\n";
        std::cerr << "  --embedding-model   Path to all-MiniLM-L6-v2 GGUF (requires -DUCS_USE_LLAMA=ON)\n";
        std::cerr << "  --slm-model         Path to SmolLM2 GGUF for V2/V3 reranker (requires -DUCS_USE_LLAMA=ON)\n";
        return 1;
    }

    std::string dataDir = getDataDir();

    ClassifierConfig config;
    config.catalogPath = dataDir + "/UCS v8.2.1 - UCS v8.2.1.csv";
    config.embeddingIndexPath = dataDir + "/ucs_embeddings.bin";
    config.embeddingModelPath = embeddingModelPath.empty()
        ? (dataDir + "/all-MiniLM-L6-v2-Q8_0.gguf")
        : embeddingModelPath;
    config.slmModelPath = slmModelPath.empty()
        ? (dataDir + "/SmolLM2-135M-Instruct-Q4_K_S.gguf")
        : slmModelPath;

    ClassifierMode mode = ClassifierMode::V3_Hybrid;
    if (modeStr == "v1") mode = ClassifierMode::V1_EmbeddingOnly;
    else if (modeStr == "v2") mode = ClassifierMode::V2_SlmOnly;
    else if (modeStr == "v3") mode = ClassifierMode::V3_Hybrid;

    UcsClassifier classifier(config);
    auto result = classifier.Classify(filename, mode);

    const char* modeName = "V3";
    if (mode == ClassifierMode::V1_EmbeddingOnly) modeName = "V1";
    else if (mode == ClassifierMode::V2_SlmOnly) modeName = "V2";

    std::cout << "Mode: " << modeName << "\n";
    std::cout << "CatID: " << result.cat_id << ", FormatedName: " << result.formatted_name << "\n";

    std::string ext = FilenameNormalizer::GetExtension(filename);
    std::string finalName = build_final_filename(result.cat_id, result.formatted_name, ext);
    std::cout << "Final filename: " << finalName << "\n";

    return 0;
}
