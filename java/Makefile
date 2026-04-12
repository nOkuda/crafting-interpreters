SOURCEFILES := $(shell find src/ -name '*.java' -print)

bin/com/craftinginterpreters/lox/Lox.class: $(SOURCEFILES)
	javac -d bin $(SOURCEFILES)

clean:
	rm -rf bin/com

.PHONY: clean
