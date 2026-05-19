#pragma once
// =============================================================
// Hi Script! — валидатор кода игрока.
// Если на машине установлены g++ / python / node — пытаемся
// скомпилировать и запустить; иначе сравниваем с эталонным
// решением и проверяем "ключевые признаки" (sandbox-режим).
// =============================================================

using namespace System;

namespace HiScript {

    public ref class CodeValidationResult {
    public:
        property bool    Success;
        property String^ ActualOutput;
        property String^ Diagnostic;     // текст ошибки или подсказка
        property bool    UsedSandbox;    // true, если запускали в sandbox-режиме
    };

    public ref class CodeValidator abstract sealed {
    public:
        // Запустить пользовательский код и сравнить вывод с ожидаемым.
        // language: "cpp", "python", "javascript", "typescript", ...
        static CodeValidationResult^ Validate(
            String^ language, String^ userCode,
            String^ expectedOutput, String^ stdinInput);

    private:
        static CodeValidationResult^ Sandbox(String^ language, String^ userCode, String^ expectedOutput);
        static CodeValidationResult^ RunCpp(String^ userCode, String^ expectedOutput, String^ stdinInput);
        static CodeValidationResult^ RunPython(String^ userCode, String^ expectedOutput, String^ stdinInput);
        static CodeValidationResult^ RunJavaScript(String^ userCode, String^ expectedOutput, String^ stdinInput);
        static CodeValidationResult^ RunJava(String^ userCode, String^ expectedOutput, String^ stdinInput);
        static CodeValidationResult^ RunGo(String^ userCode, String^ expectedOutput, String^ stdinInput);
        static CodeValidationResult^ RunPhp(String^ userCode, String^ expectedOutput, String^ stdinInput);
        static CodeValidationResult^ RunKotlin(String^ userCode, String^ expectedOutput, String^ stdinInput);
        static CodeValidationResult^ RunSwift(String^ userCode, String^ expectedOutput, String^ stdinInput);
        static CodeValidationResult^ RunDart(String^ userCode, String^ expectedOutput, String^ stdinInput);
    };
}
