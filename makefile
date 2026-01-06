# ---------------------------------------------------------------------------- #

### Layout Configuration ###
BUILD_DIR	= build
SOURCE_DIR	= source
INCLUDE_DIR	= include

LIB_NAME	= $(BUILD_DIR)/libmuppet.a

### Compiler Configuration ###
COMPILER = gcc
override FLAGS_COM += -Wall -Wextra -pedantic
override FLAGS_DBG += $(FLAGS_COM) -g -std=c99 -D_POSIX_SOURCE=200809L
override FLAGS_REL += $(FLAGS_COM) -Werror -O2 -std=c99 -D_POSIX_SOURCE=200809L

# ---------------------------------------------------------------------------- #

#### Derived Variables ###
INCLUDES	= $(addprefix -I, $(INCLUDE_DIR))
SOURCES		= $(shell find $(SOURCE_DIR) -type f -name "*.c")
OBJECTS		= $(SOURCES:$(SOURCE_DIR)%.c=$(BUILD_DIR)%.o)

### User Rules ###
.PHONY: debug release clean

debug: FLAGS = $(FLAGS_DBG)
debug: $(LIB_NAME)

release: FLAGS = $(FLAGS_REL)
release: $(LIB_NAME)

clean:
	@rm -rf ./$(BUILD_DIR)

### C Source Build Rule ###
$(OBJECTS): LOCAL_INCLUDE = $(patsubst $(BUILD_DIR)%,-I$(INCLUDE_DIR)%,$(shell dirname $@))
$(OBJECTS): $(BUILD_DIR)%.o: $(SOURCE_DIR)%.c
	@dirname $@ | xargs mkdir -p
	@echo -e '$(shell echo $(COMPILER) | tr [:lower:] [:upper:])\t$@'
	@$(COMPILER) $(FLAGS) -c $^ $(INCLUDES) $(LOCAL_INCLUDE) -o $@

$(LIB_NAME): $(OBJECTS)
	@echo '-> $@'
	@ar rcs $@ $^

# ---------------------------------------------------------------------------- #
