#!/usr/bin/env bash
set -euo pipefail

# 始终以脚本所在目录作为项目根目录，避免从子目录执行时找错 .clang-format。
PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
CLANG_FORMAT_FILE="${PROJECT_ROOT}/.clang-format"

if [[ ! -f "${CLANG_FORMAT_FILE}" ]]; then
    echo "错误：未找到 ${CLANG_FORMAT_FILE}" >&2
    exit 1
fi

if ! command -v clang-format >/dev/null 2>&1; then
    echo "错误：未找到 clang-format，请先安装 clang-format。" >&2
    exit 1
fi

echo "使用配置：${CLANG_FORMAT_FILE}"
echo "开始格式化 C/C++ 文件（已排除 build 目录）..."

mapfile -d '' FILES < <(
    find "${PROJECT_ROOT}" \
        -path "${PROJECT_ROOT}/build" -prune -o \
        -type f \( \
            -name '*.c' -o \
            -name '*.cc' -o \
            -name '*.cpp' -o \
            -name '*.cxx' -o \
            -name '*.h' -o \
            -name '*.hh' -o \
            -name '*.hpp' -o \
            -name '*.hxx' \
        \) -print0
)

if [[ ${#FILES[@]} -eq 0 ]]; then
    echo "未找到需要格式化的 C/C++ 文件。"
    exit 0
fi

clang-format -i --style=file:"${CLANG_FORMAT_FILE}" "${FILES[@]}"

echo "格式化完成，共处理 ${#FILES[@]} 个文件。"
