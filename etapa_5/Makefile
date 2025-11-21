# Compilador e ferramentas
CC = gcc
FLEX = flex
BISON = bison
CFLAGS = -Wall -g -Wno-unused-function -Wno-unused-variable
LDFLAGS = 
TARGET = etapa5

# Arquivos fonte
FLEX_SOURCE = scanner.l
BISON_SOURCE = parser.y
C_SOURCES = $(filter-out parser.tab.c lex.yy.c,$(wildcard *.c))
GENERATED_C = parser.tab.c lex.yy.c
HEADERS = $(wildcard *.h) parser.tab.h

OBJECTS = $(patsubst %.c,%.o,$(C_SOURCES) $(GENERATED_C))

all: $(TARGET)

$(TARGET): $(GENERATED_C) $(C_SOURCES)
	$(CC) $(CFLAGS) -o $@ $(C_SOURCES) $(GENERATED_C) $(LDFLAGS)

parser.tab.c parser.tab.h: $(BISON_SOURCE)
	$(BISON) -d -v $(BISON_SOURCE)

lex.yy.c: $(FLEX_SOURCE) parser.tab.h
	$(FLEX) $(FLEX_SOURCE)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(GENERATED_C) parser.tab.h parser.output *.o

package: clean
	tar czf /tmp/$(TARGET).tgz *.c *.h *.l *.y Makefile 2>/dev/null || tar czf /tmp/$(TARGET).tgz --exclude='.git' --exclude='*.tgz' *
	mv /tmp/$(TARGET).tgz .

install-deps:
	sudo apt-get update && sudo apt-get install -y flex bison gcc make

help:
	@echo "Alvos disponíveis:"
	@echo "  all       - Compila o projeto"
	@echo "  clean     - Remove gerados"
	@echo "  package   - Cria tgz para entrega"
	@echo "  install-deps - Instala flex/bison"
	@echo "  tests     - Executa a suíte de testes em tests/*.src"

.PHONY: all clean package install-deps help tests

.PRECIOUS: parser.tab.c parser.tab.h lex.yy.c

tests: $(TARGET)
	@echo "[tests] Rodando $(TARGET) nos casos em tests/*.src" >&2
	@FAIL=""; \
	for src in tests/*.src; do \
	  [ -e "$$src" ] || continue; \
	  name=$$(basename "$$src" .src); \
	  expect=tests/$$name.expect; \
	  printf "Teste %s: " "$$name"; \
	  out_file=$$(mktemp); \
	  $(CURDIR)/$(TARGET) < "$$src" > "$$out_file" 2>/dev/null; \
	  status=$$?; \
	  out=$$(cat "$$out_file"); rm -f "$$out_file"; \
	  case "$$name" in \
	    fail_*) \
	      if [ $$status -ne 0 ]; then echo "OK(erro esperado)"; else echo "FALHOU(erro não ocorreu)"; FAIL=1; fi; \
	      continue ;; \
	  esac; \
	  if [ ! -s "$$expect" ]; then echo "SEM EXPECT"; continue; fi; \
	  first=$$(head -n1 "$$expect"); \
	  if echo "$$out" | grep -q "$$first"; then echo "OK"; else echo "FALHOU"; echo "--- Saída ---"; echo "$$out" | head -n 20; FAIL=1; fi; \
	 done; \
	 if [ -n "$$FAIL" ]; then echo "Alguns testes falharam" >&2; exit 1; else echo "Todos os testes passaram." >&2; fi
