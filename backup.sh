#!/bin/bash
# Copies the binary data file to a timestamped backup in backups/.
# Usage: ./backup.sh [datafile]   (default: students.dat)

DATA_FILE="${1:-students.dat}"
BACKUP_DIR="backups"

if [ ! -f "$DATA_FILE" ]; then
    echo "Error: data file '$DATA_FILE' not found." >&2
    exit 1
fi

mkdir -p "$BACKUP_DIR" || exit 1
STAMP=$(date +%Y%m%d_%H%M%S)
DEST="$BACKUP_DIR/${DATA_FILE%.dat}_$STAMP.dat"

if cp "$DATA_FILE" "$DEST"; then
    echo "Backup created: $DEST"
else
    echo "Error: backup failed." >&2
    exit 1
fi
