#!/bin/bash

C_FILE=ex12_1.c
EXE_FILE=ex12_1

num_testcases=5

# コメントチェック
size100="size=100:"
size1000="size=1000:"
size10000="size=10000:"
size100000="size=100000:"
analysis="考察:"

case "$(uname -s)" in
    Linux*)
        OS="linux"
        ;;

    Darwin*)
        OS="mac"
        ;;

    *)
        echo "この環境ではテストできません。"
        echo ""
        exit 1
        ;;
esac

# local での test の場合はコンパイルせず既存のバイナリで実行
if [ $# -eq 1 ] && [ "$1" = "local" ]; then
    if [ ! -f "$EXE_FILE" ]; then
        echo "===== 結果: コンパイル失敗（バイナリファイルが見つかりません）====="
        echo ""
        exit 1
    fi
else
    # 通常のコンパイルプロセス
    gcc -o "$EXE_FILE" "$C_FILE" -D DEBUG_FLG=1
    
    # コンパイルの成功を確認
    if [ $? -ne 0 ]; then
        echo "===== 結果: コンパイル失敗 ====="
        echo ""
        exit 1
    fi
fi

# コメントが記述されているかチェック
c_text=$(cat $C_FILE | tr -d ' \t\n' | sed 's|\*/.*||')
# 所要時間の結果が含まれているかチェック
for size_num in $size100 $size1000 $size10000 $size100000; do
    pattern="${size_num}[0-9]*\.[0-9]*\[sec\]"
    if [[ ! $c_text =~ $pattern ]]; then
        echo "===== 結果: 所要時間の結果が正しく記述されていません ====="
        echo ""
        exit 1
    fi
done
# 考察が含まれているかチェック
analysis_pattern="${analysis}.+"
if [[ ! $c_text =~ $analysis_pattern ]]; then
    echo "===== 結果: 考察が記述されていません ====="
    echo ""
    exit 1
fi

# 一時ファイルを作成
temp_output="./locked/temp_output.txt"
temp_error="./locked/temp_error.txt"
hash_output="./locked/hash_output.txt"

# 選択されたテストケースを実行
for idx in $(seq -w 0 $((num_testcases - 1))); do
    input="./locked/cases/${EXE_FILE}/in/$idx.txt"
    expect1="./locked/cases/${EXE_FILE}/$OS/P1/out/$idx.txt"
    expect2="./locked/cases/${EXE_FILE}/$OS/P2/out/$idx.txt"
    expect3="./locked/cases/${EXE_FILE}/$OS/P3/out/$idx.txt"
    expect4="./locked/cases/${EXE_FILE}/$OS/P4/out/$idx.txt"
    "./$EXE_FILE" < $input > $temp_output 2> $temp_error
    echo $(cat $temp_output) | tr -d ', \t\n' | sed -e 's/[0-9]\.[0-9]\{3\}\[sec\]//g' | shasum -a 256 | awk '{print $1}' > $hash_output
    
    echo "テストケース: 入力: $(cat $input)"
    if [ -s "$temp_error" ]; then
        echo "===== 結果: エラー ====="
        echo "$(cat $temp_error)"
        echo ""
        rm "$temp_output" "$temp_error" "$hash_output"
        exit 1
    elif ! diff -q $expect1 $hash_output > /dev/null 2>&1 && ! diff -q $expect2 $hash_output > /dev/null 2>&1 && ! diff -q $expect3 $hash_output > /dev/null 2>&1 && ! diff -q $expect4 $hash_output > /dev/null 2>&1; then
        echo "===== 結果: 失敗 ====="
        echo "あなたの出力:"
        echo "$(cat $temp_output)"
        echo ""
        rm "$temp_output" "$temp_error" "$hash_output"
        exit 1
    fi
done

echo "===== 結果: 成功 ====="
echo ""

# 一時ファイルを削除
rm "$temp_output" "$temp_error" "$hash_output"