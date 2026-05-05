Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

Set-Location $PSScriptRoot

if (Test-Path .\mixed_demo.exe) {
    Remove-Item .\mixed_demo.exe -Force
}

# 仅使用64位MinGW gcc + GNU汇编语法文件，不走16位工具链。
# 使用静态链接减少目标机运行时依赖。
gcc .\c\main.c .\masm\asm_add.s -static -static-libgcc -o .\mixed_demo.exe

Write-Host "Build OK: $PSScriptRoot\mixed_demo.exe"
