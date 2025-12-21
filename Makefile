.PHONY: all clean s21_cat s21_grep rebuild

all: s21_cat s21_grep

s21_cat:
	@$(MAKE) -C src/cat s21_cat

s21_grep:
	@$(MAKE) -C src/grep s21_grep

clean:
	@$(MAKE) -C src/cat clean
	@$(MAKE) -C src/grep clean

rebuild: clean all