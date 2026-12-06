TITLE := PS4 Calculator
VERSION := 01.00
TITLE_ID := CALC00001
CONTENT_ID := IV0000-CALC00001_00-PS4CALCULATOR000
TOOLCHAIN := $(OO_PS4_TOOLCHAIN)
CC := clang
CXX := clang++
LD := ld.lld
PKG := $(TOOLCHAIN)/bin/linux
INTDIR := build
LIBS := -lc -lkernel -lc++ -lSceLibcInternal -lSceUserService -lSceVideoOut -lSceAudioOut -lScePad -lSceSysmodule -lSDL2
CXXFLAGS := --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -c -O2 -isysroot $(TOOLCHAIN) -isystem $(TOOLCHAIN)/include -isystem $(TOOLCHAIN)/include/c++/v1
LDFLAGS := -m elf_x86_64 -pie --script $(TOOLCHAIN)/link.x --eh-frame-hdr -L$(TOOLCHAIN)/lib $(LIBS) $(TOOLCHAIN)/lib/crt1.o
SOURCES := $(wildcard src/*.cpp)
OBJECTS := $(patsubst src/%.cpp,$(INTDIR)/%.o,$(SOURCES))
ASSETS := $(shell find assets -type f ! -name 'icon0.svg' 2>/dev/null | LC_ALL=C sort)
MODULES := $(wildcard sce_module/*)
all: $(CONTENT_ID).pkg
$(INTDIR):
	mkdir -p $(INTDIR)
$(INTDIR)/%.o: src/%.cpp | $(INTDIR)
	$(CXX) $(CXXFLAGS) -o $@ $<
eboot.bin: $(OBJECTS)
	$(LD) $(OBJECTS) -o $(INTDIR)/calculator.elf $(LDFLAGS)
	$(PKG)/create-fself -in=$(INTDIR)/calculator.elf -out=$(INTDIR)/calculator.oelf --eboot "eboot.bin" --paid 0x3800000000000011
	cp $(INTDIR)/calculator.oelf eboot.bin
sce_sys/param.sfo: Makefile
	$(PKG)/PkgTool.Core sfo_new $@
	$(PKG)/PkgTool.Core sfo_setentry $@ APP_TYPE --type Integer --maxsize 4 --value 1
	$(PKG)/PkgTool.Core sfo_setentry $@ APP_VER --type Utf8 --maxsize 8 --value '$(VERSION)'
	$(PKG)/PkgTool.Core sfo_setentry $@ ATTRIBUTE --type Integer --maxsize 4 --value 0
	$(PKG)/PkgTool.Core sfo_setentry $@ CATEGORY --type Utf8 --maxsize 4 --value 'gd'
	$(PKG)/PkgTool.Core sfo_setentry $@ CONTENT_ID --type Utf8 --maxsize 48 --value '$(CONTENT_ID)'
	$(PKG)/PkgTool.Core sfo_setentry $@ DOWNLOAD_DATA_SIZE --type Integer --maxsize 4 --value 0
	$(PKG)/PkgTool.Core sfo_setentry $@ SYSTEM_VER --type Integer --maxsize 4 --value 0
	$(PKG)/PkgTool.Core sfo_setentry $@ TITLE --type Utf8 --maxsize 128 --value '$(TITLE)'
	$(PKG)/PkgTool.Core sfo_setentry $@ TITLE_ID --type Utf8 --maxsize 12 --value '$(TITLE_ID)'
	$(PKG)/PkgTool.Core sfo_setentry $@ VERSION --type Utf8 --maxsize 8 --value '$(VERSION)'
pkg.gp4: eboot.bin sce_sys/param.sfo sce_sys/icon0.png sce_sys/about/right.sprx $(MODULES) $(ASSETS)
	python3 tools/make_gp4.py --out $@ --content-id $(CONTENT_ID) $^
$(CONTENT_ID).pkg: pkg.gp4
	$(PKG)/PkgTool.Core pkg_build $< .
clean:
	rm -rf $(INTDIR) eboot.bin pkg.gp4 sce_sys/param.sfo *.pkg
.PHONY: all clean