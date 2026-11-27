BUILD_DIR = build

ifeq ($(OS),Windows_NT)
    EXE = $(BUILD_DIR)/estudio_app.exe
else
    EXE = $(BUILD_DIR)/estudio_app
endif

.PHONY: all roda verifica limpa

all:
	cmake -B $(BUILD_DIR)
	cmake --build $(BUILD_DIR)

roda: all
	$(EXE)

verifica: all
	@echo "Executando verificacao do portao..."
	@output=$$($(EXE)); \
	echo "$$output"; \
	last_line=$$(echo "$$output" | tail -n 1 | tr -d '\r'); \
	if [ "$$last_line" = "vivos=0" ]; then \
		echo "Portao aprovado: vivos=0"; \
	else \
		echo "Falha no portao: ultima linha nao eh vivos=0"; \
		exit 1; \
	fi

limpa:
	cmake -E remove_directory $(BUILD_DIR)
