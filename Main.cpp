#include <iostream>
#include <filesystem>
#include <fstream>
#include <chrono>
#include <limits>
#include <cctype>
#include "Algorithm/Aho-Corasick.hpp"
#include <poppler/cpp/poppler-document.h>
#include <poppler/cpp/poppler-page.h>


namespace fs = std::filesystem;

std::string extractFromPDF(const fs::path& pdf_Path){
    std::unique_ptr<poppler::document> doc(poppler::document::load_from_file(pdf_Path.string()));
    if (!doc) return "";

    std::string full_text = "";
    for (int i = 0; i < doc->pages(); ++i) {
        std::unique_ptr<poppler::page> p(doc->create_page(i));
        if (p) {
            auto utf8 = p->text().to_utf8();
            full_text.append(utf8.begin(), utf8.end());
            full_text += " ";
        }
    }
    return full_text;
}

std::string toLowercase(const std::string& text){
    std::string result = text;
    for (char &c : result) {
        c = std::tolower(c);
    }
    return result;
}

int main(){
    fs::path keywords_dir = "./keywords";
    fs::path cvs_dir = "./cvs";

    std::vector<fs::path> keyword_files;
    std::cout << "Available Keyword Entries:\n";
    
    int index = 1;
    for (const auto& entry : fs::directory_iterator(keywords_dir)) {
        if (entry.path().extension() == ".txt") {
            keyword_files.push_back(entry.path());
            std::cout << index << ". " << entry.path().stem().string() << " (" << entry.path().filename().string() << ")\n";
            index++;
        }
    }

    if (keyword_files.empty()) {
        std::cerr << "Error: No .txt files found in " << keywords_dir << "\n";
        return 1;
    }

    int choice = 0;
    while (choice < 1 || choice > keyword_files.size()) {
        std::cout << "\nEnter the number of the keyword profile you want to use: ";
        std::cin >> choice;
        if (std::cin.fail() || choice < 1 || choice > keyword_files.size()) {
            std::cin.clear(); 
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
            std::cout << "Invalid selection. Please try again.\n";
        }
    }

    fs::path selected_file = keyword_files[choice - 1];
    std::cout << "\nLoading keywords from: " << selected_file.filename().string() << "\n";

    auto setup_start = std::chrono::high_resolution_clock::now();

    AhoCorasick ac;
    std::ifstream infile(selected_file);
    std::string keyword;
    int word_count = 0;

    while(std::getline(infile, keyword)){
        if(!keyword.empty()){
            ac.insert(toLowercase(keyword));
            word_count++;
        }
    }

    ac.build();

    auto setup_end = std::chrono::high_resolution_clock::now();
    auto setup_duration = std::chrono::duration_cast<std::chrono::milliseconds>(setup_end - setup_start).count();
    std::cout << "Successfully initialized automaton with " << word_count << " keywords.\n";
    std::cout << ">> Setup/Build Time: " << setup_duration << " ms\n";

    auto processing_start = std::chrono::high_resolution_clock::now();
    int total_cvs = 0;
    
    for(const auto& entry : fs::directory_iterator(cvs_dir)){
        if(entry.path().extension() == ".pdf"){
            total_cvs++;
            std::string cv_text = extractFromPDF(entry.path());
            cv_text = toLowercase(cv_text);

            vector<Match> matches = ac.search(cv_text);
            int count = matches.size();

            std::cout << "CV: " << entry.path().filename().string()  << " | Keyword Matches: " << count << "\n";
        }

    }

    auto processing_end = std::chrono::high_resolution_clock::now();
    auto processing_duration = std::chrono::duration_cast<std::chrono::milliseconds>(processing_end - processing_start).count();

    std::cout << "---------------------------------\n";
    std::cout << "Processed " << total_cvs << " CV(s) total.\n";
    std::cout << ">> Total Search & Extraction Time: " << processing_duration << " ms ";
    
    if (total_cvs > 0) {
        std::cout << "(" << (processing_duration / total_cvs) << " ms per CV average)\n";
    }

    return 0;
}