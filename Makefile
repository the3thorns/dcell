LIBRARY_PATH="$LIBRARY_PATH:./include/"

SOURCES="./src"

all:
	gcc -o main "$SOURCES"
