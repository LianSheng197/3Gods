#!/usr/bin/env bash

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SOURCE_FILE="$SCRIPT_DIR/main.cpp"
BIN_DIR="$SCRIPT_DIR/bin"
OUTPUT_FILE="$BIN_DIR/main"
LOG_FILE="$SCRIPT_DIR/batch-test.log"
TMP_OUTPUT="$(mktemp)"
TMP_LOG="$(mktemp)"
trap 'rm -f "$TMP_OUTPUT" "$TMP_LOG"' EXIT
TOTAL_RUNS=100
STARTED_AT="$(date '+%Y-%m-%d %H:%M:%S %z')"
START_MS="$(date +%s%3N)"

# 編譯
mkdir -p "$BIN_DIR"
g++ -std=c++17 -Wall -Wextra -O2 "$SOURCE_FILE" -o "$OUTPUT_FILE"

# 初始化暫存檔並開始紀錄
: > "$LOG_FILE"
: > "$TMP_LOG"
for run_index in $(seq 1 "$TOTAL_RUNS"); do
    "$OUTPUT_FILE" > "$TMP_OUTPUT"

    awk -v run_index="$run_index" '
    function trim(text) {
        sub(/^[[:space:]]+/, "", text);
        sub(/[[:space:]]+$/, "", text);
        return text;
    }

    function simplify_question(text,   asker, target, guess, answer, tmp) {
        asker = text;
        sub(/^詢問 /, "", asker);
        sub(/：.*/, "", asker);

        tmp = text;
        sub(/^.*我認為 /, "", tmp);
        target = tmp;
        sub(/ 是 .*/, "", target);

        guess = tmp;
        sub(/^[^ ]+ 是 /, "", guess);
        sub(/，你會回答 .*/, "", guess);

        answer = text;
        sub(/^.*你會回答 /, "", answer);
        sub(/ 嗎\?"$/, "", answer);

        return asker ":\"" target "|" guess "|" answer "\"";
    }

    function simplify_identity(text) {
        sub(/^[ABC] 神的身份：/, "", text);
        return text;
    }

    /^問題 [0-9]+：$/ {
        question_id = $2;
        gsub(/：/, "", question_id);
        next;
    }

    /^詢問 / {
        questions[question_id] = simplify_question(trim($0));
        next;
    }

    /^得到的回答為：/ {
        answers[question_id] = trim(substr($0, length("得到的回答為：") + 1));
        next;
    }

    $0 == "你猜測的身份" {
        mode = "guess";
        next;
    }

    $0 == "神的真實身份" {
        mode = "real";
        next;
    }

    /^[ABC] 神的身份：/ {
        line = trim($0);
        if (mode == "guess") {
            guess[++guess_count] = simplify_identity(line);
        } else if (mode == "real") {
            real[++real_count] = simplify_identity(line);
        }
        next;
    }

    /恭喜你！/ {
        result = "PASS";
        next;
    }

    /很遺憾/ {
        result = "FAIL";
        next;
    }

    END {
        guess_text = guess[1] "|" guess[2] "|" guess[3];
        real_text = real[1] "|" real[2] "|" real[3];

        printf "#%03d <%s> q1=[%s] a1=%s; q2=[%s] a2=%s; q3=[%s] a3=%s; guess=[%s] real=[%s]\n", run_index, result, questions[1], answers[1], questions[2], answers[2], questions[3], answers[3], guess_text, real_text;
    }
    ' "$TMP_OUTPUT" >> "$TMP_LOG"
done

ENDED_AT="$(date '+%Y-%m-%d %H:%M:%S')"
END_MS="$(date +%s%3N)"
DURATION_MS=$((END_MS - START_MS))
PASS_COUNT="$(grep -c '<PASS>' "$TMP_LOG" || true)"
FAIL_COUNT="$(grep -c '<FAIL>' "$TMP_LOG" || true)"

# 正式寫入檔案
{
    echo "Batch Test Summary"
    echo "=================="
    echo
    echo "+------------------+---------------------------+"
    printf "| %-16s | %-25s |\n" "Started At" "$STARTED_AT"
    printf "| %-16s | %-25s |\n" "Ended At" "$ENDED_AT"
    printf "| %-16s | %-25s |\n" "Duration (ms)" "$DURATION_MS"
    printf "| %-16s | %-25s |\n" "Total Runs" "$TOTAL_RUNS"
    printf "| %-16s | %-25s |\n" "Pass Count" "$PASS_COUNT"
    printf "| %-16s | %-25s |\n" "Fail Count" "$FAIL_COUNT"
    echo "+------------------+---------------------------+"
    echo
    echo "Run Records"
    echo "==========="
    echo
    cat "$TMP_LOG"
} > "$LOG_FILE"

echo "已保存 $TOTAL_RUNS 筆測試紀錄至 $LOG_FILE"
