CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror

.PHONY: all test clean
all: billing_machine c_store_solutions

billing_machine: src/billing_machine.c
	$(CC) $(CFLAGS) $< -o $@

c_store_solutions: src/c_store_solutions.c
	$(CC) $(CFLAGS) $< -o $@

test: all
	python3 tests/test_billing.py ./billing_machine
	python3 tests/test_store.py ./c_store_solutions

clean:
	rm -f billing_machine billing_machine.exe c_store_solutions c_store_solutions.exe
