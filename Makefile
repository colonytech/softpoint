# softpoint: iso c11, integers only, 512 bytes.
#   make          the module, and the tests at -O3 and -O0
#   make test     every check: the core at two levels, the proofs, the module and the driver
#   make bench    what a date of touch costs on this machine
CC       ?= cc
LEAN     ?= lean
NODE     ?= node
WASM_CC  ?= $(firstword $(wildcard /opt/homebrew/opt/llvm/bin/clang) clang)
FLAGS    := -std=c11 -Wall -Wextra -Werror -ffp-contract=off
WFLAGS   := --target=wasm32 -O3 -mbulk-memory -fno-builtin -nostdlib -std=c11 -Wall -Wextra -Werror -Wl,--no-entry -Wl,--export-dynamic -Wl,--strip-all
CORE     := native/softpoint.c native/softpoint.h

.PHONY: all test lean bench clean
all: wasm/softpoint.wasm build/test_o3 build/test_o0
build/test_o3: tests/test_softpoint.c $(CORE)
	@mkdir -p build
	$(CC) -O3 $(FLAGS) tests/test_softpoint.c native/softpoint.c -o $@
build/test_o0: tests/test_softpoint.c $(CORE)
	@mkdir -p build
	$(CC) -O0 $(FLAGS) tests/test_softpoint.c native/softpoint.c -o $@
build/bench: tools/bench.c $(CORE)
	@mkdir -p build
	$(CC) -O3 $(FLAGS) tools/bench.c native/softpoint.c -o $@
wasm/softpoint.wasm: $(CORE)
	@mkdir -p wasm
	$(WASM_CC) $(WFLAGS) native/softpoint.c -o $@
lean:
	$(LEAN) -DwarningAsError=true proofs/lean/softpoint.lean > build/lean.txt || { cat build/lean.txt; exit 1; }
	@! grep -q sorryAx build/lean.txt && echo "$$(grep -c 'depends on axioms\|does not depend' build/lean.txt) theorems, 0 sorry"
test: all lean
	./build/test_o3 | tee build/o3.txt
	@./build/test_o0 > build/o0.txt && cmp build/o3.txt build/o0.txt && echo "-O0 and -O3 leave one transcript"
	$(NODE) tests/verify.mjs $$(./build/test_o3 digest)
bench: build/bench
	./build/bench
clean:
	rm -rf build

# the law is a glean file. glean checks it, walks its journey out and back on one page and one bank, and holds that walk to the c
# it prints on three builds. then the core is held to the law: tests/law_plane.c on the c glean prints, three ways.
# the glass stands on the touch port of the machine. tests/law_glass.c has the core write it, a finger put, moved and lifted, and
# holds the core to laws/glass.glean on it. then the machine goes on the journey with the glass the core wrote.
GLEAN_AT := .build/glean/.build/toolchain/bin/glean
GLEAN    ?= $(or $(shell command -v glean 2>/dev/null),$(GLEAN_AT))
GLEAN_COMMIT := $(shell awk '/"stack"/{s=1} s && /"commit"/{gsub(/[^0-9a-f]/,"",$$2); print $$2; exit}' architecture-lock.json)
# the glean the lock names is built again where the lock has come to name another
GLEAN_HAS := $(shell git -C .build/glean rev-parse HEAD 2>/dev/null)
.PHONY: glean-moved
glean-moved:
$(GLEAN_AT): $(if $(filter $(GLEAN_COMMIT),$(GLEAN_HAS)),,glean-moved)
	@mkdir -p .build
	@test -d .build/glean || git clone -q https://git.colony.technology/glean .build/glean
	@git -C .build/glean fetch -q && git -C .build/glean checkout -q $(GLEAN_COMMIT)
	@$(MAKE) -s -C .build/glean build
.PHONY: laws
laws: tests/law_plane.c laws/plane.glean tests/law_glass.c laws/glass.glean | $(if $(filter $(GLEAN_AT),$(GLEAN)),$(GLEAN_AT))
	@"$(GLEAN)" --laws laws
	@set -eu; d=$$(mktemp -d); trap 'rm -rf "$$d"' EXIT; \
	 "$(GLEAN)" --law laws/plane.glean > "$$d/plane.inc"; \
	 cc -std=c11 -Wall -Wextra -Werror -Wno-unused-function -ffp-contract=off -O3 -I"$$d" tests/law_plane.c -o "$$d/o3" -lm; \
	 cc -std=c11 -Wall -Wextra -Werror -Wno-unused-function -ffp-contract=off -O0 -I"$$d" tests/law_plane.c -o "$$d/o0" -lm; \
	 cc -std=c11 -Wall -Wextra -Werror -Wno-unused-function -ffp-contract=off -O2 -DGLEAN_TRUE -I"$$d" tests/law_plane.c -o "$$d/true" -lm; \
	 O3=$$("$$d/o3"); O0=$$("$$d/o0"); TR=$$("$$d/true" 2>"$$d/w.txt"); \
	 test "$$O3" = "$$O0" && test "$$O3" = "$$TR"; \
	 grep -Eq '^[0-9]+ numbers were asked for and 0 of them were wrong$$' "$$d/w.txt"; \
	 echo "the core held to the law: $$O3"
	@set -eu; d=$$(mktemp -d); trap 'rm -rf "$$d"' EXIT; \
	 "$(GLEAN)" --law laws/glass.glean > "$$d/glass.inc"; \
	 cc -std=c11 -Wall -Wextra -Werror -Wno-unused-function -ffp-contract=off -O3 -I"$$d" tests/law_glass.c -o "$$d/o3" -lm; \
	 cc -std=c11 -Wall -Wextra -Werror -Wno-unused-function -ffp-contract=off -O0 -I"$$d" tests/law_glass.c -o "$$d/o0" -lm; \
	 cc -std=c11 -Wall -Wextra -Werror -Wno-unused-function -ffp-contract=off -O2 -DGLEAN_TRUE -I"$$d" tests/law_glass.c -o "$$d/true" -lm; \
	 O3=$$("$$d/o3" "$$d/glass.planes"); O0=$$("$$d/o0"); TR=$$("$$d/true" 2>"$$d/w.txt"); \
	 test "$$O3" = "$$O0" && test "$$O3" = "$$TR"; \
	 grep -Eq '^[0-9]+ numbers were asked for and 0 of them were wrong$$' "$$d/w.txt"; \
	 echo "the core held to the law: $$O3"; \
	 "$(GLEAN)" --run laws/glass.glean --touch "$$d/glass.planes" > "$$d/met.txt"; \
	 grep -Eq '^met: [0-9]+ instructions, seen [0-9a-f]{16}, returned$$' "$$d/met.txt"; \
	 echo "the glass the core wrote, through the touch port of the machine: $$(head -1 "$$d/met.txt")"
