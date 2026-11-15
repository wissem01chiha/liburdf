/*
 * Copyright 2024-2026 Wissem Chiha <chihawissem08@gmail.com>
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include <cxxopts/include/cxxopts.hpp>
#include <iostream>

int main(int argc, char* argv[]) {

    cxxopts::Options options("urdf", "library command line utility\n");
    options.add_options()("h,help", "Print help");
    options.add_options()("version", "Print version");

    if (argc == 1) {
        std::cout << "Usage: urdf <options>\n\n";
        std::cout << options.help() << '\n';
        return 0;
    }

    try {
        auto result = options.parse(argc, argv);
        
        if (result.count("help")) {
            std::cout << options.help() << std::endl;
            std::cout << "Commands:\n";
            std::cout << "  check_urdf <model.urdf>\n";
            std::cout << "  urdf_to_graphviz <model.urdf>\n";
            return 0;
        }
        if (result.count("version"))
        {
            std::cout << "0.1.2" << std::endl;
            return 0;
        }
    }
    catch (const cxxopts::exceptions::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    };

    return 0;
}