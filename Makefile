.PHONY: all debug release sanitize clean

all: debug

debug sanitize: BUILD_TYPE := Debug
debug: CMAKE_ARGS := -DCMAKE_CXX_FLAGS_DEBUG="-g"
sanitize: CMAKE_ARGS := -DCMAKE_CXX_FLAGS_DEBUG="-fsanitize=address,undefined -g"
release: BUILD_TYPE := Release

debug release sanitize:
	cmake -S . -B build/$@ -DCMAKE_BUILD_TYPE=$(BUILD_TYPE) $(CMAKE_ARGS)
	+cmake --build build/$@

clean:
	@for dir in build/debug build/release build/sanitize; do \
		if [ -f "$$dir/CMakeCache.txt" ]; then \
			cmake --build "$$dir" --target clean || exit 1; \
		fi; \
	done
