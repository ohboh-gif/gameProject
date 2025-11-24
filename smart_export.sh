#!/bin/bash

INPUT_DIR="assets/svg"
OUTPUT_DIR="assets/png"

# Create output root
mkdir -p "$OUTPUT_DIR"

# Find ALL .svg files in any subfolder
find "$INPUT_DIR" -type f -name "*.svg" | while read file; do
    # Remove input_dir prefix from file path
    relative_path="${file#$INPUT_DIR/}"

    # Separate folder path and name
    folder=$(dirname "$relative_path")
    name=$(basename "$relative_path" .svg)

    # Create matching folder in output
    mkdir -p "$OUTPUT_DIR/$folder"

    # Output files
    out1="$OUTPUT_DIR/$folder/${name}_1x.png"
    out2="$OUTPUT_DIR/$folder/${name}_2x.png"
    out4="$OUTPUT_DIR/$folder/${name}_4x.png"

    # Export only if needed
    if [ ! -f "$out1" ] || [ "$file" -nt "$out1" ] ||
       [ ! -f "$out2" ] || [ "$file" -nt "$out2" ] ||
       [ ! -f "$out4" ] || [ "$file" -nt "$out4" ]; then

        echo "Exporting updated: $relative_path"

        inkscape "$file" --export-type=png --export-filename="$out1" --export-dpi=96
        inkscape "$file" --export-type=png --export-filename="$out2" --export-dpi=192
        inkscape "$file" --export-type=png --export-filename="$out4" --export-dpi=384
    else
        echo "No change, skipping: $relative_path"
    fi

done
