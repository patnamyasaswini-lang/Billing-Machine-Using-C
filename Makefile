CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror

.PHONY: all test clean
all: billing_machine

billing_machine: src/billing_machine.c
	$(CC) $(CFLAGS) $< -o $@

test: billing_machine
	python3 tests/test_billing.py ./billing_machine

clean:
	rm -f billing_machine billing_machine.exe
