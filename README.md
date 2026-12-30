
# MAP - Modeling Architectural Platform

This is a framework designed and built by expert modeling/simulation
engineers in the industry.  Its purpose is to provide a set of
classes, tools, and flows to aid in modeling/simulation of complex
hardware for the purpose of performance analysis and better hardware
designs.

These classes and tools are also designed to work with existing
platforms like Gem5 and SystemC while providing more abstract and
flexible methodologies for quick analysis and study.

MAP is broken into two parts:
1. **Sparta** -- A set of C++ classes (C++17) used to construct, bind, and run full simulation designs and produce performance analysis data in text form, database form, or HDF5. It's a modeling framework.
1. **Helios** -- A set of python tools used to visualize, analyze, and deep dive data generated for a Sparta-built simulator.  It's a visualization toolset.

## Current Regression Status

[![CircleCI](https://circleci.com/gh/sparcians/map.svg?style=svg)](https://circleci.com/gh/sparcians/map)
[![MacOS Build Status](https://dev.azure.com/sparcians/map/_apis/build/status/sparcians.map?branchName=master&label=MacOS)](https://dev.azure.com/sparcians/map/_build/latest?definitionId=1&branchName=master)
[![Documentation](https://github.com/sparcians/map/workflows/Documentation/badge.svg)](https://sparcians.github.io/map/)

## Cloning MAP

[NOTE] map_v1 is no longer supported. map_v2.2 will be deprecated by the end of 2027.

Current development branches:

| Release  | Major Changes                                                                       |
|----------|-------------------------------------------------------------------------------------|
| map_v2.0 | Development prior to SimDB integration                                              |
| map_v2.1 | SimDB integration/report generation support                                         |
| map_v2.2 | TreeNode Extensions API Update                                                      |
| map_v3.0 | Brand new Argos pipeline collection mechanism coupled with a brand new Argos viewer |

Clone MAP with the `--recursive` option to also clone the git
submodules, and `--branch map_v3.0` to clone the latest stable v3.0.
`master` branch of Sparta should never be used (development).

- `git clone git@github.com:sparcians/map.git --recursive --branch map_v3.0`

## Building the Components of MAP

The MAP repository has a handful of dependencies, which are listed below.

## Required Packages

The following packages are needed to build `map/sparta`.  The versions
listed are known to work, however, newer versions of these libraries
should work as well.  The Helios tools (described below) require
additional packages.

- (cmake) cmake v3.22
- (libboost-all-dev) boost 1.74.0
- (yaml-cpp-dev) YAML CPP 0.7.0
- (rapidjson-dev) RapidJSON CPP 1.1.0
- (libsqlite3-dev) SQLite3 3.37.2
- (libhdf5-dev) HDF5 1.10.7
- (clang++) Clang, Version: 14.0.0 OR (g++) v13.0.0 or greater

These packages were tested with Ubuntu 22.02/24.04 (as well as WSL).
Use `apt`, `yum` or `brew` to install.

```
apt-get install cmake libboost-all-dev yaml-cpp-dev rapidjson-dev libsqlite3-dev libhdf5-dev clang++
```

### Building Sparta

Clone map:
```
git clone --recursive git@github.com:sparcians/map --branch map_v3.0
```

Build sparta:
```
cd map/sparta && mkdir release && cd release
cmake -DCMAKE_BUILD_TYPE=Release ..
make
```

Install the libraries and headers locally on your system:
```
sudo cmake --install . --prefix /usr/local
```

Build a simulator like Olympia from https://github.com/riscv-software-src/riscv-perf-model

### Building Helios

The `map/helios` tools consists of two parts:

- Argos for pipeline visualization
- Plato for deep-dive analysis

Admittedly, the Plato tool set is stale and requires updating.  The
developers of MAP suggest ignoring Plato for now (unless the reader
wishes to take up the task :wink:).

Argos is fully supported in `map_v3.0` and deprecated in older
versions.  Argos in map_v3.0 (and master) uses SimDB, which is a
submodule of map/sparta.  Follow the directions in the SimDB
[README](https://github.com/sparcians/simdb#requirements) for which
packages are required for SimDB/Argos.
