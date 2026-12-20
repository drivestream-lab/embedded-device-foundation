.PHONY: check test test-sanitize run clean format-check cppcheck-check core-iso

BUILD_DIR ?= build
SAN_DIR ?= build-san

check: format-check cppcheck-check core-iso
	cmake -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Debug
	cmake --build $(BUILD_DIR)

format-check:
	@command -v clang-format >/dev/null 2>&1 || { echo "clang-format is required for make check"; exit 1; }
	clang-format --dry-run --Werror $$(find include src tests -name '*.c' -o -name '*.h')

cppcheck-check:
	@command -v cppcheck >/dev/null 2>&1 || { echo "cppcheck is required for make check"; exit 1; }
	cppcheck --std=c17 --error-exitcode=1 --inline-suppr --enable=warning -I include -I src/core src tests

core-iso:
	@bash scripts/check_core_iso.sh

test: check
	cmake --build $(BUILD_DIR) --target test_lifecycle
	$(BUILD_DIR)/test_lifecycle
	$(MAKE) test-sanitize

test-sanitize:
	@if printf 'int main(void){return 0;}\n' | $(CC) -fsanitize=address,undefined -x c - -o /tmp/ed-san-probe >/dev/null 2>&1; then \
		cmake -S . -B $(SAN_DIR) -DCMAKE_BUILD_TYPE=Debug -DENABLE_SANITIZERS=ON; \
		cmake --build $(SAN_DIR) --target test_lifecycle; \
		$(SAN_DIR)/test_lifecycle; \
	else \
		echo "ASan/UBSan not supported by this compiler; unsanitized unit suite still ran"; \
	fi

run: check
	$(BUILD_DIR)/{{ cookiecutter.library_name | replace('-', '_') }}_host

clean:
	rm -rf $(BUILD_DIR) $(SAN_DIR)
