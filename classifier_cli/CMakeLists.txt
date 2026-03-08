#
# classifier_cli - Standalone CLI for UCS filename classification
#
add_executable(classifier_cli main.cpp)

target_link_libraries(classifier_cli PRIVATE Classifier)
target_include_directories(classifier_cli PRIVATE ${CMAKE_SOURCE_DIR}/Classifier/Include)
