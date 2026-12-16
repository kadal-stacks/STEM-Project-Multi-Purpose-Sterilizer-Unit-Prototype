####### MCU #######

## STC8H1K08 STC8H8K64U
MCU                 ?= STC8G1K08A
MCU_IRAM            ?= 256
# 1024, 2048, 3072, 4096, 8192
MCU_XRAM            ?= 1024
# 8192, 16384, 32768, 65536
MCU_CODE_SIZE       ?= 8192

# ## STC8H1K08
# MCU                 ?= STC8H1K08
# MCU_IRAM            ?= 256
# MCU_XRAM            ?= 1024
# MCU_CODE_SIZE       ?= 8192

# ## STC8H8K64U
# MCU                 ?= STC8H8K64U
# MCU_IRAM            ?= 256
# MCU_XRAM            ?= 8192
# MCU_CODE_SIZE       ?= 65536

##### Project #####

PROJECT             ?= app
# The path for generated files
BUILD_DIR           = build

TOOCHAIN_PREFIX     ?= C:/ExeTools/msys64/ucrt64/bin/

# C source folders
USER_CDIRS          := user
# C source single files
USER_CFILES         :=
USER_INCLUDES       := user


# Set 24 MHz in STC-ISP. The HAL groups G1K08A under G1K08.
LIB_FLAGS := __CONF_FOSC=24000000UL __CONF_MCU_MODEL=MCU_MODEL_STC8G1K08 __CONF_CLKDIV=0

include ./rules.mk

$(BDIR)/user/main.rel: user/constants.h
