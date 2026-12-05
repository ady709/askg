CXX = g++
CXXFLAGS = -O3 -std=c++17
LDFLAGS = -lcurl
TARGET = askg
PREFIX = /usr/local/bin

# Default target - Compile binary
all: $(TARGET)

$(TARGET): askg.cpp
	$(CXX) $(CXXFLAGS) askg.cpp $(LDFLAGS) -o $(TARGET)

# Instalation + help
install: $(TARGET)
	@echo "Installing $(TARGET) to $(PREFIX)... (may require sudo password)"
	sudo install -m 755 $(TARGET) $(PREFIX)/$(TARGET)
	@echo ""
	@echo "========================================================"
	@echo "✅ Installation sucesful!"
	@echo "Add these lines to your ~/.bashrc"
	@echo "(or .zshrc):"
	@echo ""
	@echo "  export GEMINI_API_KEY=<your google api key>"
	@echo "  export GEMINI_MODEL=\"gemini-3.5-flash-lite\"  # (or another model name, not mandatory, this is default)"
	@echo ""
	@echo "Then restart your terminal or type: source ~/.bashrc"
	@echo "========================================================"

# Uninstall
uninstall:
	@echo "Removing $(TARGET) from $(PREFIX)..."
	sudo rm -f $(PREFIX)/$(TARGET)
	@echo ""
	@echo "========================================================"
	@echo "🗑️ Program removed."
	@echo "Additionally consider removing lines with GEMINI_API_KEY"
	@echo "and GEMINI_MODEL from your ~/.bashrc (or ~/.zshrc)."
	@echo "========================================================"

# Clean up
clean:
	rm -f $(TARGET)

.PHONY: all clean install uninstall

