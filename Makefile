EXES=start-c start-go

all: $(EXES)

check:
	ruff check
	go vet start.go

clean:
	rm -f $(EXES)

format:
	ruff format
	go fmt start.go

start-c: start.c
	clang -O2 -o $@ $?

start-go: start.go
	go build -o $@ $?
