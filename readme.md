# Gemini CLI Assistant ⚡

A lightning-fast, minimalist command-line utility written in **C++** to query Google's Gemini models directly from your terminal with zero startup overhead.
Remark:
This program was completely written by gemini-3.5-flash-lite, including this readme and makefile. English translations and this remark are the only manual changes made by me. Gemini has done really a good work here!

## Features

- **Zero-Overhead Performance:** Built in native C++ using `libcurl`. Starts instantly without the interpreter startup lag of Python or Node.js.
- **Concise by Default:** Instructed via system prompts to deliver brief, factual answers suited for terminal workflows.
- **Automatic Local Logging:** Seamlessly logs every query and response to your home directory (`~/.gemini_cli.log`).
- **Environment-Driven Configuration:** Easily configure your API key and model choice via environment variables.

---

## Prerequisites & Dependencies

Before compiling, make sure you have the required development libraries installed (Debian/Ubuntu/MX Linux):

```bash
sudo apt update
sudo apt install build-essential libcurl4-openssl-dev nlohmann-json3-dev
```

---

## Installation

Clone the repository and install the utility system-wide using the provided Makefile:

```bash
git clone https://github.com/your-username/gemini-cli.git
cd gemini-cli
make
sudo make install
```

---

## Configuration

Add your Google Gemini API key and preferred model to your shell configuration file (e.g., `~/.bashrc` or `~/.zshrc`):

```bash
export GEMINI_API_KEY="your_actual_api_key_here"
export GEMINI_MODEL="gemini-2.5-flash"  # Optional: defaults to gemini-2.5-flash if unset
```

Reload your shell configuration:
```bash
source ~/.bashrc
```

---

## Usage

You can pass queries directly as arguments without needing quotation marks:

```bash
gemini How do I check disk space in Linux?
gemini explain quicksort algorithm briefly
```

---

## Logging

All interactions are automatically appended to:
```text
~/.gemini_cli.log
```

---

## Uninstallation

To remove the binary from your system:
```bash
sudo make uninstall
```

---

## License

This project is open-source and available under the [MIT License](LICENSE).
