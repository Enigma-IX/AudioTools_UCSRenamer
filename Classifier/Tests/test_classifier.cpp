#include "FilenameNormalizer.h"
#include "FilenameBuilder.h"
#include "FormattedNameHeuristic.h"
#include "LlmOutputParser.h"
#include <cassert>
#include <iostream>

static void test_filename_normalizer() {
    assert(FilenameNormalizer::Normalize("a_Random Sound from a frog - in water.wav") == "random sound from a frog in water");
    assert(FilenameNormalizer::GetExtension("file.wav") == "wav");
    assert(FilenameNormalizer::GetExtension("file") == "wav"); // default
    std::cout << "FilenameNormalizer: OK\n";
}

static void test_filename_builder() {
    std::string r = build_final_filename("ANMLAmph", "Random_Frog_In_Water", "wav");
    assert(r == "ANMLAmph_Random_Frog_In_Water.wav");
    std::cout << "FilenameBuilder: OK\n";
}

static void test_formatted_name_heuristic() {
    std::string r = format_name_heuristic("random frog in water");
    assert(r == "Random_Frog_Water"); // "in" is filler, removed
    std::cout << "FormattedNameHeuristic: OK\n";
}

static void test_llm_output_parser() {
    auto r = parse_llm_output("CatID: ANMLAmph, FormatedName: Random_Frog_In_Water");
    assert(r && r->cat_id == "ANMLAmph" && r->formatted_name == "Random_Frog_In_Water");

    auto r2 = parse_llm_output("invalid");
    assert(!r2);
    std::cout << "LlmOutputParser: OK\n";
}

int main() {
    test_filename_normalizer();
    test_filename_builder();
    test_formatted_name_heuristic();
    test_llm_output_parser();
    std::cout << "All tests passed.\n";
    return 0;
}
