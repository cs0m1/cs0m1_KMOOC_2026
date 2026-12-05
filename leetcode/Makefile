# make test: minden megoldás lefordítása és tesztelése (UB- és határellenőrzéssel, szivárgásfigyeléssel)
CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -pedantic -O1 -fsanitize=undefined,bounds-strict -fsanitize-trap=all
WRAP    = -Wl,--wrap=malloc,--wrap=calloc,--wrap=realloc,--wrap=free
TESTS   = $(sort $(wildcard tests/t[0-9][0-9].c))
BUILD   = /tmp/leetcode-tests-$(USER)

.PHONY: test clean

test:
	@mkdir -p $(BUILD); fail=0; \
	for t in $(TESTS); do \
	    n=$$(basename $$t .c); \
	    $(CC) $(CFLAGS) -o $(BUILD)/$$n $$t tests/leakcheck.c $(WRAP) || { echo "FAIL  $$n (fordítási hiba)"; fail=1; continue; }; \
	    $(BUILD)/$$n || fail=1; \
	done; \
	if [ $$fail -eq 0 ]; then echo "Mind a $(words $(TESTS)) megoldás átment."; else echo "VAN HIBÁS MEGOLDÁS"; exit 1; fi

clean:
	rm -rf $(BUILD)
