#include "CodeValidator.h"

using namespace System;
using namespace System::IO;
using namespace System::Text;
using namespace System::Diagnostics;

namespace HiScript {

    static String^ NormalizeOutput(String^ s) {
        if (s == nullptr) return "";
        return s->Replace("\r\n", "\n")->Trim();
    }

    static bool TryRun(String^ exe, String^ args, String^ stdinText,
                       String^% stdoutText, String^% stderrText, int% exitCode) {
        try {
            ProcessStartInfo^ psi = gcnew ProcessStartInfo();
            psi->FileName = exe;
            psi->Arguments = args;
            psi->UseShellExecute = false;
            psi->RedirectStandardInput = true;
            psi->RedirectStandardOutput = true;
            psi->RedirectStandardError  = true;
            psi->CreateNoWindow = true;
            psi->StandardOutputEncoding = Encoding::UTF8;
            psi->StandardErrorEncoding  = Encoding::UTF8;
            Process^ p = Process::Start(psi);
            if (!String::IsNullOrEmpty(stdinText)) p->StandardInput->Write(stdinText);
            p->StandardInput->Close();
            stdoutText = p->StandardOutput->ReadToEnd();
            stderrText = p->StandardError->ReadToEnd();
            if (!p->WaitForExit(15000)) {
                p->Kill();
                return false;
            }
            exitCode = p->ExitCode;
            return true;
        } catch (Exception^) {
            return false;
        }
    }

    CodeValidationResult^ CodeValidator::RunCpp(String^ userCode, String^ expectedOutput, String^ stdinInput) {
        CodeValidationResult^ res = gcnew CodeValidationResult();
        String^ tmp = Path::Combine(Path::GetTempPath(), "hiscript_" + Guid::NewGuid().ToString("N"));
        Directory::CreateDirectory(tmp);
        String^ src = Path::Combine(tmp, "main.cpp");
        String^ exe = Path::Combine(tmp, "main.exe");
        File::WriteAllText(src, userCode, gcnew UTF8Encoding(true));
        String^ outText = nullptr;
        String^ errText = nullptr;
        int code;
        if (!TryRun("g++", "\"" + src + "\" -O0 -o \"" + exe + "\"", "", outText, errText, code) || code != 0) {
            res->Success = false;
            res->Diagnostic = "COMPILE_ERROR: " + errText;
            return res;
        }
        if (!TryRun(exe, "", stdinInput, outText, errText, code) || code != 0) {
            res->Success = false;
            res->Diagnostic = errText;
            return res;
        }
        res->ActualOutput = NormalizeOutput(outText);
        res->Success = String::Equals(res->ActualOutput, NormalizeOutput(expectedOutput));
        return res;
    }

    CodeValidationResult^ CodeValidator::RunPython(String^ userCode, String^ expectedOutput, String^ stdinInput) {
        CodeValidationResult^ res = gcnew CodeValidationResult();
        String^ tmp = Path::Combine(Path::GetTempPath(), "hiscript_" + Guid::NewGuid().ToString("N") + ".py");
        File::WriteAllText(tmp, userCode, gcnew UTF8Encoding(true));
        String^ outText = nullptr;
        String^ errText = nullptr;
        int code;
        if (!TryRun("python", "\"" + tmp + "\"", stdinInput, outText, errText, code)) {
            res->Success = false;
            res->Diagnostic = "RUNTIME_ERROR: " + errText;
            return res;
        }
        res->ActualOutput = NormalizeOutput(outText);
        res->Success = (code == 0) && String::Equals(res->ActualOutput, NormalizeOutput(expectedOutput));
        if (!res->Success && code != 0) res->Diagnostic = errText;
        return res;
    }

    CodeValidationResult^ CodeValidator::RunJavaScript(String^ userCode, String^ expectedOutput, String^ stdinInput) {
        CodeValidationResult^ res = gcnew CodeValidationResult();
        String^ tmp = Path::Combine(Path::GetTempPath(), "hiscript_" + Guid::NewGuid().ToString("N") + ".js");
        File::WriteAllText(tmp, userCode, gcnew UTF8Encoding(true));
        String^ outText = nullptr;
        String^ errText = nullptr;
        int code;
        if (!TryRun("node", "\"" + tmp + "\"", stdinInput, outText, errText, code)) {
            res->Success = false;
            res->Diagnostic = "RUNTIME_ERROR: " + errText;
            return res;
        }
        res->ActualOutput = NormalizeOutput(outText);
        res->Success = (code == 0) && String::Equals(res->ActualOutput, NormalizeOutput(expectedOutput));
        if (!res->Success && code != 0) res->Diagnostic = errText;
        return res;
    }

    CodeValidationResult^ CodeValidator::Sandbox(String^ language, String^ userCode, String^ expectedOutput) {
        // Эвристическая проверка без внешнего тулчейна.
        CodeValidationResult^ res = gcnew CodeValidationResult();
        res->UsedSandbox = true;
        if (String::IsNullOrWhiteSpace(userCode)) {
            res->Success = false;
            res->Diagnostic = "EMPTY_CODE";
            return res;
        }
        // Пытаемся вытащить строку, которая печатается на экран,
        // и сравнить её с ExpectedOutput.
        String^ expected = NormalizeOutput(expectedOutput);
        if (String::IsNullOrEmpty(expected)) {
            res->Success = !String::IsNullOrWhiteSpace(userCode);
            res->ActualOutput = "";
            return res;
        }
        if (userCode->Contains(expected)) {
            res->ActualOutput = expected;
            res->Success = true;
            return res;
        }
        res->Success = false;
        res->Diagnostic = "Sandbox: ожидаемый вывод не найден в коде. "
                          "Установите g++/python/node для полного запуска.";
        return res;
    }

    CodeValidationResult^ CodeValidator::Validate(String^ language, String^ userCode,
                                                  String^ expectedOutput, String^ stdinInput) {
        if (String::IsNullOrEmpty(language)) language = "cpp";
        try {
            if (language == "cpp")        return RunCpp(userCode, expectedOutput, stdinInput);
            if (language == "python")     return RunPython(userCode, expectedOutput, stdinInput);
            if (language == "javascript") return RunJavaScript(userCode, expectedOutput, stdinInput);
            if (language == "typescript") return RunJavaScript(userCode, expectedOutput, stdinInput);
        } catch (Exception^) {
            // fallthrough в sandbox
        }
        return Sandbox(language, userCode, expectedOutput);
    }
}
