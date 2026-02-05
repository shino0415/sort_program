#!/bin/bash

# lockedディレクトリにあるcheck-linux.c, または, check-mac.cをコンパイル
case "$(uname -s)" in
    Linux*)
        gcc -o check ./locked/check-linux.c
        ;;

    Darwin*)
        gcc -o check ./locked/check-mac.c
        ;;

    *)
        echo "この環境ではテストできません。./test.shは実行せずに提出してください。"
        exit 1
        ;;
esac

# checkを実行し、エラーがあれば終了
./check
if [ $? -ne 0 ]; then
    echo "この環境ではテストできません。./test.shは実行せずに提出してください。"
    rm check
    exit 1
fi
rm check

# 課題番号を引数で受け取る
kadai_numbers=3

# all: すべてのテストを実行する
kadai_number=$1

# 引数がない場合
if [ -z $kadai_number ]; then
    echo "error: 課題番号を指定してください。"
    exit 1
fi

# 引数の数は1つのみ
if [ $# -ne 1 ]; then
    echo "error: 引数の数が間違っています。"
    exit 1
fi

# 引数が"all"以外の場合
if [ "$kadai_number" != "all" ]; then
    # 数値かどうかを判定
    expr "$kadai_number" + 1 > /dev/null 2>&1
    if [ $? -ge 2 ]; then
        echo "error: 引数は課題番号か'all'で指定してください。"
        exit 1
    fi
    # 数値が1以上の整数かどうかを判定
    if [ $kadai_number -lt 1 ] || [ $kadai_number -gt $kadai_numbers ]; then
        echo "error: 課題$kadai_numberは存在しません。"
        exit 1
    fi
fi

if [ "$kadai_number" = "1" ] || [ "$kadai_number" = "all" ]; then
    echo "Start testing ex12_1.c"
    ./locked/ex12_1.sh local
fi

if [ "$kadai_number" = "2" ] || [ "$kadai_number" = "all" ]; then
    echo "Start testing ex12_2.c"
    ./locked/ex12_2.sh local
fi

if [ "$kadai_number" = "3" ] || [ "$kadai_number" = "all" ]; then
    echo "Start testing ex12_3.c"
    ./locked/ex12_3.sh local
fi

# 終了
echo "All tests have been completed !!"
exit 0