BUILD_DIR = build
EXE = $(BUILD_DIR)/estudio_app

.PHONY: all roda verifica limpa

all:
	cmake -B $(BUILD_DIR)
	cmake --build $(BUILD_DIR)

roda: all
	$(EXE)

verifica: all
	@$(EXE) | tail -n 1 | grep -q "^vivos=0$$" && echo "Portao aprovado: vivos=0" || (echo "Falha no portao: ultima linha nao eh vivos=0" && exit 1)

limpa:
	cmake -E remove_directory $(BUILD_DIR)
