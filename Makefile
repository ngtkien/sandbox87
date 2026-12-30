# SPDX-License-Identifier: GPL-2.0-or-later
VIAL_DIR ?= ../vial-qmk
BOARD := deng/sandbox87
TARGET := $(abspath $(VIAL_DIR))/keyboards/$(BOARD)
SOURCE := $(abspath keyboards/$(BOARD))

.PHONY: build
build:
	@command -v dfu-suffix >/dev/null || { echo 'Install dfu-util (dfu-suffix required)' >&2; exit 1; }
	@test -f "$(VIAL_DIR)/quantum/vial.c" || { echo 'Set VIAL_DIR to a Vial-QMK checkout' >&2; exit 1; }
	@mkdir -p "$(dir $(TARGET))"
	@if [ ! -e "$(TARGET)" ]; then ln -s "$(SOURCE)" "$(TARGET)"; fi
	@test "$$(realpath "$(TARGET)")" = "$(SOURCE)" || { echo 'Refusing to replace an existing keyboard target' >&2; exit 1; }
	$(MAKE) -C "$(VIAL_DIR)" $(BOARD):vial
	dfu-suffix -c "$(VIAL_DIR)/deng_sandbox87_vial.bin"
	install -Dm644 "$(VIAL_DIR)/deng_sandbox87_vial.bin" build/SandBox87-vial.bin
