CXX      := c++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra
DAYS     := $(patsubst %/,%,$(wildcard day*/))

.PHONY: $(DAYS) clean

# `make day1` builds build/day1, then runs it
$(DAYS): %: build/%
	./build/$@
#	cd $@ && ../build/$@    # use this instead if the program reads files relative to dayN/

build/%: %/main.cpp | build
	$(CXX) $(CXXFLAGS) $< -o $@

build:
	mkdir -p build

clean:
	rm -rf build
