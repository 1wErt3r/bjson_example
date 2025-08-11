# BJSON Parser Example

This project demonstrates the usage of Haiku's BJSON parser library, which provides efficient JSON parsing capabilities for Haiku applications.

## Overview

The BJSON parser is a streaming JSON parser that processes JSON data incrementally, making it memory-efficient for large JSON documents. This example showcases various features of the parser including:

- Pretty printing of JSON data
- JSON statistics collection
- Parsing to BMessage objects
- Custom event listeners for specialized processing

## Features

The example includes three different parsing modes:

1. **Pretty Print Mode** (default): Formats and displays JSON in a human-readable format with proper indentation
2. **Statistics Mode**: Collects and displays statistics about the JSON structure (object count, array count, etc.)
3. **BMessage Mode**: Parses JSON directly into Haiku's BMessage format

## Building

To build the project, simply run:

```bash
make
```

This will create the `bjson_example` executable in the project directory.

## Usage

```bash
./bjson_example [options] [file]
```

### Options:
- `--pretty`   Pretty print the JSON (default)
- `--stats`    Show JSON statistics
- `--message`  Parse to BMessage and display
- `--help`     Show help information

If no file is specified, the program reads from standard input.

### Examples:

```bash
# Pretty print a JSON file
./bjson_example test.json

# Show statistics for a JSON file
./bjson_example --stats test.json

# Parse JSON to BMessage
./bjson_example --message test.json

# Process JSON from stdin
echo '{"name": "Haiku", "version": 1}' | ./bjson_example
```

## Sample JSON

A sample JSON file (`test.json`) is included with the project:

```json
{
  "system": "Haiku",
  "version": 1.0,
  "architecture": "x86_64",
  "features": [
    "modern",
    "fast",
    "BeOS-compatible"
  ],
  "metadata": {
    "created": "2024",
    "maintainer": "Haiku Team",
    "license": "MIT"
  },
  "active": true,
  "deprecated": null
}
```

## Code Structure

The example consists of:

1. **FileDataIO** - A custom BDataIO implementation for reading from FILE*
2. **StructuredJsonListener** - An event listener that formats and prints JSON with proper indentation
3. **JsonStatsListener** - An event listener that collects statistics about the JSON structure
4. **Main function** - Command-line interface that demonstrates the different parsing modes

## Requirements

- Haiku operating system
- Haiku development tools (gcc, make)
- Haiku libraries (libbe, libshared)

## License

This example code is provided as a demonstration of the BJSON parser capabilities and is freely available for use and modification.