Changelog
=========

#### CHANGES (19-12-2026)

- Added build shared library support for bazel based build closing [issues/59](https://github.com/wissem01chiha/liburdf/issues/59)
- Fix Uninitialized scalar field in version default constructor [issues/70](https://github.com/wissem01chiha/liburdf/issues/70)
- Fix all perfoemance related issues [issues/68](https://github.com/wissem01chiha/liburdf/issues/68) giving variable copied when it could be moved in coverity scan
- Added fuzzing testing support using LLVM libFuzzer in [fuzz](/fuzz/) directory 
- Fixed a stack-buffer-overflow [issues/75](https://github.com/wissem01chiha/liburdf/issues/75) in str2array utils function
   
#### CHANGES (15-11-2026)

- Major command line interafce scripts improvements and fixes 
- Removed urdf_parse script and replace it with clean urdf_check one
- Added urdf script as an entry point for versioing and help information
- Added regression test suite suppot for cli scripts using [nihtest](https://nih.at/nihtest/nihtest.conf.html) tool 
- Added LIBURDF_BUILD_REGRESS_TESTS cmake option 
- Added regresion github action CI support

#### CHANGES (25-10-2026)

  - liburdf version 0.1.2 release
  - Fixed reported issues #20, #21, #33–#40, and #45, including parsing and build/install bugs.
  - Preserve multiple visual and collision elements per link and keep omitted optional blocks absent.
  - Improved URDF version, inertia, joint-limit, mesh, and material parsing with regression tests.
  - Improved cmake builds and added sanitizer support.
  - Added sonar-cloud project analysis support 

#### CHANGES (04-10-2026)

  - Added sscanf_w wrapper function for portable sscanf on unix and windows platforms
  - Added support for double quoted and single quoted version tags in xml to support
    what xml.etree.ElementTree python package writes.
    
#### CHANGES (13-09-2026)

  - liburdf version 0.1.1 release with some bug fixes

#### CHANGES (06-09-2026)

  - Initial liburdf version 0.1.0 release
  
#### CHANGES (22-07-2026)
  - Cleanup cmake scripts for modular plugin design 
  - Cleanup documenttaion in /docs folder 
  - Configure documenation with github-pages and just-the-docs jekyll theme

#### CHANGES (05-04-2026)

- Cleanup CMake Scripts 
- Add CMakeSettings.json file 
- Added bazel CI support
  
#### CHANGES (21-03-2026)
- Re‑uploaded the project under the `liburdf` name with **MIT license** terms to a private GitHub repository,
  after being removed in 2025 due to lack of maintenance and support.
- Added the first Bazel build system scripts.
- Moved all build scripts and helpers into a dedicated `tools` folder.
- Updated the `clang-format` style file to match **Google Style** guidelines.
- Added `assimp` library support as the official 3D object loader and removed `tinyobjectloader` from the `third_party` modules.
- Initialized the `test/fixtures` folder.
- Planned Lua bindings.

#### CHANGES (10-02-2025)

- Removed the 3D visualization engine.
- Updated Doxygen layout documentation.
- Refactored the `include/` and `src/` folders for modularity.
- Planned to use OpenMP for parallel parsing.
- Remove the dependancy on c++ iostreams, **print(std::cout)** replaced by **toString()** function,
  for better language bindings
- Removed **Conan** integration; will support only **vcpkg**.

#### CHANGES (24-01-2025)
- Removed the example scripts, as they already exist in `README.md`.  
  The `examples` folder will now only contain samples of files, meshes, or related configurations.
- Updated the `README.md` file with the latest changes.
- Added a scripting engine written in C++, located in the `script/` folder.
- Built the Conan recipe for dependency management.
- Compressed the `meshes` folder into a `.rar` archive to improve download speed.
- Updated Doxygen configuration files for documentation generation.
- Removed unnecessary lines from `.gitignore`.

#### CHANGES (01-11-2024)

- First experimental version.