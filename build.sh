#!/bin/sh
# SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
# SPDX-License-Identifier: EUPL-1.2
#
# Download the two libraries that are not packaged by most distributions and
# build everything into build/bin. Run it again to rebuild.
set -e
cd "$(dirname "$0")"

OPEN62541_TAG=v1.2.2
PVB_COMMIT=cae4102fc5d6e185f36936d223becd4537f6ad7c
JOBS=$(nproc 2>/dev/null || echo 2)

for tool in git cmake cc c++ python3 pkg-config; do
	command -v $tool >/dev/null || { echo "$tool is missing, see docs/installation.md"; exit 1; }
done
mkdir -p deps

# rllib: only its sources are needed
if [ ! -f deps/pvb/rllib/lib/rldataacquisition.cpp ]; then
	echo "Downloading rllib..."
	rm -rf deps/pvb
	git init -q deps/pvb
	git -C deps/pvb fetch -q --depth 1 https://github.com/pvbrowser/pvb $PVB_COMMIT
	git -C deps/pvb checkout -q FETCH_HEAD
fi

# open62541: built as a static library in deps/open62541
if ! ls deps/open62541/lib*/libopen62541.a >/dev/null 2>&1; then
	echo "Downloading and building open62541 $OPEN62541_TAG..."
	rm -rf deps/open62541-src deps/open62541-build
	git clone -q --depth 1 --branch $OPEN62541_TAG https://github.com/open62541/open62541 deps/open62541-src
	cmake -S deps/open62541-src -B deps/open62541-build -DCMAKE_BUILD_TYPE=Release \
		-DBUILD_SHARED_LIBS=OFF -DUA_NAMESPACE_ZERO=REDUCED -DUA_FORCE_WERROR=OFF \
		-DCMAKE_POLICY_VERSION_MINIMUM=3.5 -DCMAKE_INSTALL_PREFIX="$PWD/deps/open62541" >/dev/null
	cmake --build deps/open62541-build -j "$JOBS" --target install >/dev/null
fi

cmake -S . -B build "$@"
cmake --build build -j "$JOBS"
echo
echo "Done: the programs are in build/bin"
