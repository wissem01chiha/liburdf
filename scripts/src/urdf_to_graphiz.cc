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
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

// a port for ros urdf_to_graphiz command line script
// https://docs.ros.org/en/diamondback/api/urdf/html/urdf__to__graphiz_8cpp_source.html

#include <cxxopts/include/cxxopts.hpp>
#include <loguru/loguru.hpp>

#include "urdf.h"

int main(int argc, char** argv) {

    loguru::g_preamble_date = false;
    loguru::g_preamble_time = false;
    loguru::g_preamble_uptime = false;
    loguru::g_preamble_thread = false;
    loguru::g_preamble_file = false;
    loguru::g_preamble_verbose = false;
    loguru::set_fatal_handler(nullptr);

  // TiXmlDocument robot_model_xml;
  //  robot_model_xml.LoadFile(argv[1]);
  //  TiXmlElement *robot_xml = robot_model_xml.FirstChildElement("robot");
  //  if (!robot_xml){
  //   std::cerr << "ERROR: Could not load the xml into TiXmlElement" <<
  //   std::endl; return -1;
  //  }

  // Model robot;
  // if (!robot.initXml(robot_xml)){
  //    LOG_F(ERROR, "ERROR: Model Parsing the xml failed" );
  //    return -1;
  //  }
  //  std::string output = robot.toString();

  // printTree(robot.getRoot(), output+".gv");
  // std::cout << "Created file " << output << ".gv" << std::endl;

  // std::string command = "dot -Tpdf "+output+".gv  -o "+output+".pdf";
  // system(command.c_str());
  LOG_F(INFO, "created file .pdf");
  return 0;
}