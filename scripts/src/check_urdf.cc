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

// a port for ros check_urdf command line script
// https://github.com/ros/urdfdom/blob/230f51a4d2a302d3082d704286f39b834a5e39ae/urdf_parser/src/check_urdf.cpp

#include <cxxopts/include/cxxopts.hpp>
#include <iostream>
#include <loguru/loguru.hpp>

#include "urdf.h"

int main(int argc, char* argv[]) {

    loguru::g_preamble_date = false;
    loguru::g_preamble_time = false;
    loguru::g_preamble_uptime = false;
    loguru::g_preamble_thread = false;
    loguru::g_preamble_file = false;
    loguru::g_preamble_verbose = false;
    loguru::set_fatal_handler(nullptr);

  cxxopts::Options options("check_urdf", "Parse and validate urdf model files\n");

  options.add_options()
      ("f,file", "Path to the file", cxxopts::value<std::string>()->default_value(""))
      ("v,verbose", "Print detailed information", cxxopts::value<bool>()->default_value("false"))
      ("h,help", "Print usage");

    cxxopts::ParseResult result;
    try {
        result = options.parse(argc, argv);
    }
    catch (const cxxopts::exceptions::exception& e) {
        LOG_F(ERROR, "%s", e.what());
        return 1;
    }

    if (result.count("help")) {
        std::cout << options.help() << std::endl;
        return 0;
    }

  std::string file_path = result["file"].as<std::string>();

  if (file_path.empty()) {
    LOG_F(ERROR, "No file specified. Use --file <path>.");
    return 1;
  }

  bool verbose = result["verbose"].as<bool>();

  try {
    URDFParser parser;
    int ec =parser.parse(file_path.c_str());
    if(ec != 0){
        return 1;
    }

    std::shared_ptr<Model> model_ = parser.get();

    if (verbose) {
      std::cout << model_->toString() << std::endl;
    }

    LOG_F(INFO, "Model parsed successfully: %s", file_path.c_str());

  } catch (const std::exception& e) {
    LOG_F(ERROR, "%s", e.what());
    return 1;
  }

  return 0;
}