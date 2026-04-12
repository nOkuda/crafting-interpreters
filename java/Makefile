SOURCEFILES := $(shell find src/ -name '*.java' -print)

compile: $(SOURCEFILES)
	javac -d bin $(SOURCEFILES)

clean:
	rm -rf bin/com

.PHONY: clean
