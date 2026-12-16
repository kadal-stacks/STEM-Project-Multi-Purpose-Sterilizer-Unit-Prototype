# Force cmd.exe as the shell so Windows built-in commands work consistently
SHELL          := cmd.exe

# 'make V=1' will show command details
V              ?= 0
ifeq ($(V),0)
Q              := @
NULL           := 2>nul
else
NULL           :=
endif

# Helper function for recursive file discovery (replaces Unix 'find')
rwildcard      = $(foreach d,$(wildcard $(1:=/*)),$(call rwildcard,$d,$2) $(filter $(subst *,%,$2),$d))

# Toolchain executables (assumes SDCC bin folder is in your Windows PATH)
CC             = $(TOOCHAIN_PREFIX)sdcc
AR             = $(TOOCHAIN_PREFIX)sdar
PACKIHX        = $(TOOCHAIN_PREFIX)packihx
SDRANLIB       = $(TOOCHAIN_PREFIX)sdranlib
LD             = $(PREFIX)ld
OBJCOPY        = $(PREFIX)objcopy

# Flashing configuration (override via CLI, e.g., 'make flash COM_PORT=COM4')
COM_PORT       ?= COM3
FLASH_TOOL     ?= stc8prog

TOP            = .
BDIR           = $(TOP)/$(BUILD_DIR)

# Library folders
LIB_CDIR       := src
LIB_INCLUDE    := include

# Recursively find all .c files in LIB_CDIR
LIB_CSOURCES   := $(call rwildcard,$(TOP)/$(LIB_CDIR),*.c)
LIB_RELS       = $(LIB_CSOURCES:$(TOP)/%.c=$(BDIR)/%.rel)
LIB_FWLIB      := fw_stc8.lib
LIB_INCFLAGS   := -I$(TOP)/$(LIB_INCLUDE)

# Find .c files at maxdepth 1 in USER_CDIRS
USER_CSOURCES  := $(foreach dir, $(USER_CDIRS), $(wildcard $(TOP)/$(dir)/*.c))
USER_CSOURCES  += $(addprefix $(TOP)/, $(USER_CFILES))
# Fill rel files with c files (keep source directory structure)
USER_RELS      = $(USER_CSOURCES:$(TOP)/%.c=$(BDIR)/%.rel)
# Include paths
USER_INCFLAGS  := $(addprefix -I$(TOP)/, $(USER_INCLUDES))

# Arch and target specified flags: --model-large
ARCH_FLAGS     := -mmcs51 --model-large
DEBUG_FLAGS    ?= 
# C flags
OPT            ?= --opt-code-size
CSTD           ?= --std-sdcc99
CC_CFLAGS      += $(ARCH_FLAGS) $(DEBUG_FLAGS) $(OPT) $(CSTD) $(addprefix -D, $(LIB_FLAGS))
LD_CFLAGS      += $(ARCH_FLAGS) $(DEBUG_FLAGS) $(OPT) \
                  --iram-size $(MCU_IRAM) --xram-size $(MCU_XRAM) --code-size $(MCU_CODE_SIZE) --out-fmt-ihx

# Generate and export AFLAGS
TGT_AFLAGS     += -rcs

.PHONY: all clean flash lib

all: $(BDIR)/$(PROJECT).hex
	@type "$(subst /,\,$(BDIR)/$(PROJECT).mem)"

lib: $(BDIR)/$(LIB_FWLIB)

$(BDIR)/$(LIB_CDIR)/%.rel: $(TOP)/$(LIB_CDIR)/%.c
	@echo   CC $<
	@if not exist "$(subst /,\,$(dir $@))" mkdir "$(subst /,\,$(dir $@))"
	$(Q)$(CC) $< -c $(CC_CFLAGS) $(LIB_INCFLAGS) -o $@

$(BDIR)/%.rel: $(TOP)/%.c
	@echo   CC $<
	@if not exist "$(subst /,\,$(dir $@))" mkdir "$(subst /,\,$(dir $@))"
	$(Q)$(CC) $< -c $(CC_CFLAGS) $(USER_INCFLAGS) $(LIB_INCFLAGS) -o $@

# Generate static library
$(BDIR)/$(LIB_FWLIB): $(LIB_RELS)
	@echo   AR $@
	$(Q)$(AR) $(TGT_AFLAGS) $@ $^
	$(Q)$(SDRANLIB) $@

$(BDIR)/$(PROJECT).hex: $(USER_RELS) $(BDIR)/$(LIB_FWLIB)
	@echo   CC $@
	$(Q)$(CC) $(LD_CFLAGS) $^ $(BDIR)/$(LIB_FWLIB) -o $@

clean:
	@if exist "$(subst /,\,$(BDIR))" rmdir /s /q "$(subst /,\,$(BDIR))"

flash:
	$(FLASH_TOOL) -p $(COM_PORT) -e -f "$(subst /,\,$(BDIR)/$(PROJECT).hex)"