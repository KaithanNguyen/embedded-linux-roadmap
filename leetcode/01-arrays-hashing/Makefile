# Build mỗi solution NNNN-slug.c cùng tests/NNNN-slug_test.c và chạy.
# make check            : chạy mọi bài đã có test
# make check P=0001-two-sum : chỉ chạy một bài
CC      ?= gcc
CFLAGS  ?= -std=c11 -Wall -Wextra -Wpedantic -g -O1
SAN     ?= -fsanitize=address,undefined -fno-omit-frame-pointer
BUILD   := build

TESTS   := $(wildcard tests/*_test.c)
ALL     := $(patsubst tests/%_test.c,%,$(TESTS))
P       ?= $(ALL)

.PHONY: check clean
check: $(addprefix $(BUILD)/,$(P))
	@set -e; for p in $(P); do echo "== $$p"; ./$(BUILD)/$$p; done

$(BUILD)/%: %.c tests/%_test.c | $(BUILD)
	$(CC) $(CFLAGS) $(SAN) -o $@ $^

$(BUILD):
	mkdir -p $@

clean:
	rm -rf $(BUILD)
