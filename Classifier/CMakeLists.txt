#
# Classifier module - UCS filename classification (V1, V2, V3)
#
cmake_minimum_required(VERSION 3.10)

set(CLASSIFIER_SOURCES
    Source/UcsCatalog.cpp
    Source/FilenameNormalizer.cpp
    Source/FilenameBuilder.cpp
    Source/FormattedNameHeuristic.cpp
    Source/LlmOutputParser.cpp
    Source/EmbeddingIndex.cpp
    Source/SmolLmReranker.cpp
    Source/UcsClassifier.cpp
)
if(UCS_USE_LLAMA)
    list(APPEND CLASSIFIER_SOURCES Source/LlamaEmbedding.cpp)
endif()

add_library(Classifier STATIC ${CLASSIFIER_SOURCES})

target_include_directories(Classifier PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Include
)

if(UCS_USE_LLAMA)
    target_compile_definitions(Classifier PRIVATE UCS_USE_LLAMA=1)
    target_link_libraries(Classifier PUBLIC llama)
endif()

source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${CLASSIFIER_SOURCES})

# Minimal tests
option(UCS_BUILD_TESTS "Build classifier tests" ON)
if(UCS_BUILD_TESTS)
    add_executable(classifier_tests Tests/test_classifier.cpp)
    target_link_libraries(classifier_tests PRIVATE Classifier)
    target_include_directories(classifier_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Include)
endif()
