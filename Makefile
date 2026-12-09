all:
	clear && cc get_next_line.c get_next_line_utils.c && ./a.out | cat -e
make m:
	clear && cc get_next_line.c get_next_line_utils.c && valgrind ./a.out
.PHONY: all m
