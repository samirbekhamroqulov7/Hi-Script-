#include "DatabaseManager.h"
#include "../Util/JsonReader.h"

using namespace System;
using namespace System::IO;
using namespace System::Text;
using namespace System::Globalization;
using namespace System::Collections::Generic;
using namespace System::Security::Cryptography;

namespace HiScript {

    // Статические managed-поля инициализируются значением по умолчанию (nullptr) автоматически в CLR.
    // Внешнее определение (DatabaseManager^ DatabaseManager::_instance = nullptr;) не совместимо с v145.

    int DatabaseManager::CompareAscending(LeaderboardEntry^ a, LeaderboardEntry^ b) {
        return a->Value.CompareTo(b->Value);
    }
    int DatabaseManager::CompareDescending(LeaderboardEntry^ a, LeaderboardEntry^ b) {
        return b->Value.CompareTo(a->Value);
    }

    DatabaseManager^ DatabaseManager::Instance::get() {
        if (_instance == nullptr) _instance = gcnew DatabaseManager();
        return _instance;
    }

    DatabaseManager::DatabaseManager() {
        String^ appData = Environment::GetFolderPath(Environment::SpecialFolder::ApplicationData);
        _root = Path::Combine(appData, "HiScript");
        EnsureRoot();
    }

    void DatabaseManager::EnsureRoot() {
        if (!Directory::Exists(_root)) Directory::CreateDirectory(_root);
        String^ players = Path::Combine(_root, "players");
        if (!Directory::Exists(players)) Directory::CreateDirectory(players);
    }

    String^ DatabaseManager::DataRoot::get() { return _root; }

    static String^ LegacyNormalizeName(String^ s) {
        if (String::IsNullOrEmpty(s)) return "default";
        StringBuilder^ sb = gcnew StringBuilder();
        for each (wchar_t c in s) {
            if (Char::IsLetterOrDigit(c) || c == '-' || c == '_') sb->Append(c);
            else sb->Append('_');
        }
        return sb->ToString()->ToLowerInvariant();
    }

    String^ DatabaseManager::NormalizeName(String^ s) {
        if (String::IsNullOrWhiteSpace(s)) return "default";
        String^ text = s->Trim()->ToLowerInvariant();
        // Используем SHA256 для хеширования вместо полного кодирования,
        // чтобы избежать превышения MAX_PATH (260 символов в Windows)
        SHA256^ hashAlg = SHA256::Create();
        try {
            array<unsigned char>^ hash = hashAlg->ComputeHash(Encoding::UTF8->GetBytes(text));
            StringBuilder^ sb = gcnew StringBuilder(L"n_");
            for each (unsigned char b in hash) {
                sb->Append(b.ToString("x2", CultureInfo::InvariantCulture));
            }
            return sb->ToString();
        }
        finally {
            delete hashAlg;
        }
    }

    String^ DatabaseManager::PlayerFile(String^ idOrName) {
        String^ dir = Path::Combine(_root, "players");
        String^ modern = Path::Combine(dir, NormalizeName(idOrName) + ".json");
        if (File::Exists(modern)) return modern;
        String^ legacy = Path::Combine(dir, LegacyNormalizeName(idOrName) + ".json");
        if (File::Exists(legacy)) return legacy;
        return modern;
    }

    String^ DatabaseManager::ProgressFile(String^ playerId) {
        return Path::Combine(_root, "players", NormalizeName(playerId) + ".progress.json");
    }

    String^ DatabaseManager::AchievementsFile(String^ playerId) {
        return Path::Combine(_root, "players", NormalizeName(playerId) + ".achievements.json");
    }

    String^ DatabaseManager::LeaderboardFile() {
        return Path::Combine(_root, "leaderboard.json");
    }

    // ---------- Утилиты сериализации ----------
    static String^ JsEsc(String^ s) {
        if (s == nullptr) return "";
        StringBuilder^ sb = gcnew StringBuilder();
        for each (wchar_t c in s) {
            switch (c) {
                case L'"':  sb->Append("\\\""); break;
                case L'\\': sb->Append("\\\\"); break;
                case L'\n': sb->Append("\\n");  break;
                case L'\r': sb->Append("\\r");  break;
                case L'\t': sb->Append("\\t");  break;
                default:
                    if (c < 0x20) sb->AppendFormat("\\u{0:X4}", (int)c);
                    else sb->Append(c);
                    break;
            }
        }
        return sb->ToString();
    }

    static void WriteJson(String^ path, String^ content) {
        // BOM добавляется явно для соответствия требованию "UTF-8 with BOM"
        Encoding^ utf8bom = gcnew UTF8Encoding(true);
        File::WriteAllText(path, content, utf8bom);
    }

    // ----------------- Players -----------------
    void DatabaseManager::SavePlayer(Player^ p) {
        if (p == nullptr) return;
        StringBuilder^ sb = gcnew StringBuilder();
        sb->Append("{\n");
        sb->AppendFormat("  \"id\": \"{0}\",\n",                JsEsc(p->Id));
        sb->AppendFormat("  \"name\": \"{0}\",\n",              JsEsc(p->Name));
        sb->AppendFormat("  \"avatarId\": {0},\n",              p->AvatarId);
        sb->AppendFormat("  \"avatarPath\": \"{0}\",\n",        JsEsc(p->AvatarPath));
        sb->AppendFormat("  \"locale\": \"{0}\",\n",            JsEsc(p->PreferredLocale));
        sb->AppendFormat("  \"favoriteLanguage\": \"{0}\",\n",  JsEsc(p->FavoriteLanguage));
        sb->AppendFormat("  \"xp\": {0},\n",                    p->Xp);
        sb->AppendFormat("  \"level\": {0},\n",                 p->Level);
        sb->AppendFormat("  \"coins\": {0},\n",                 p->Coins);
        sb->AppendFormat("  \"lives\": {0},\n",                 p->Lives);
        sb->AppendFormat("  \"maxLives\": {0},\n",              p->MaxLives);
        sb->AppendFormat("  \"streakDays\": {0},\n",            p->StreakDays);
        sb->AppendFormat("  \"lastLogin\": \"{0}\",\n",         p->LastLogin.ToString("o", CultureInfo::InvariantCulture));
        sb->AppendFormat("  \"createdAt\": \"{0}\",\n",         p->CreatedAt.ToString("o", CultureInfo::InvariantCulture));
        sb->AppendFormat("  \"lessonsCompleted\": {0},\n",      p->LessonsCompleted);
        sb->AppendFormat("  \"quizzesCompleted\": {0},\n",      p->QuizzesCompleted);
        sb->AppendFormat("  \"practicesCompleted\": {0},\n",    p->PracticesCompleted);
        sb->AppendFormat("  \"perfectScores\": {0},\n",         p->PerfectScores);
        sb->AppendFormat("  \"totalSecondsPlayed\": {0}\n",     p->TotalSecondsPlayed);
        sb->Append("}\n");
        WriteJson(PlayerFile(p->Name), sb->ToString());

        // Автоматически держим базовые рейтинги в актуальном состоянии.
        if (!String::IsNullOrEmpty(p->Id)) {
            UpdateLeaderboard(p->Id, LeaderboardType::GLOBAL_XP, p->Xp);
            UpdateLeaderboard(p->Id, LeaderboardType::STREAK_DAYS, p->StreakDays);
        }
    }

    Player^ DatabaseManager::LoadPlayer(String^ name) {
        String^ path = PlayerFile(name);
        if (!File::Exists(path)) return nullptr;
        JsonValue^ v = JsonReader::ParseFile(path);
        if (!v->IsObject()) return nullptr;

        Player^ p = gcnew Player();
        JsonValue^ tmp = nullptr;
        if (v->ObjValue->TryGetValue("id", tmp))                p->Id = tmp->AsString(p->Id);
        if (v->ObjValue->TryGetValue("name", tmp))              p->Name = tmp->AsString(p->Name);
        if (v->ObjValue->TryGetValue("avatarId", tmp))          p->AvatarId = (int)tmp->NumValue;
        if (v->ObjValue->TryGetValue("avatarPath", tmp))        p->AvatarPath = tmp->AsString("");
        if (v->ObjValue->TryGetValue("locale", tmp))            p->PreferredLocale = tmp->AsString("ru");
        if (v->ObjValue->TryGetValue("favoriteLanguage", tmp))  p->FavoriteLanguage = tmp->AsString("cpp");
        if (v->ObjValue->TryGetValue("xp", tmp))                p->Xp = (int)tmp->NumValue;
        if (v->ObjValue->TryGetValue("level", tmp))             p->Level = (int)tmp->NumValue;
        if (v->ObjValue->TryGetValue("coins", tmp))             p->Coins = (int)tmp->NumValue;
        if (v->ObjValue->TryGetValue("lives", tmp))             p->Lives = (int)tmp->NumValue;
        if (v->ObjValue->TryGetValue("maxLives", tmp))          p->MaxLives = (int)tmp->NumValue;
        if (v->ObjValue->TryGetValue("streakDays", tmp))        p->StreakDays = (int)tmp->NumValue;
        if (v->ObjValue->TryGetValue("lessonsCompleted", tmp))  p->LessonsCompleted = (int)tmp->NumValue;
        if (v->ObjValue->TryGetValue("quizzesCompleted", tmp))  p->QuizzesCompleted = (int)tmp->NumValue;
        if (v->ObjValue->TryGetValue("practicesCompleted", tmp))p->PracticesCompleted = (int)tmp->NumValue;
        if (v->ObjValue->TryGetValue("perfectScores", tmp))     p->PerfectScores = (int)tmp->NumValue;
        if (v->ObjValue->TryGetValue("totalSecondsPlayed", tmp))p->TotalSecondsPlayed = (int)tmp->NumValue;
        if (v->ObjValue->TryGetValue("lastLogin", tmp)) {
            DateTime dt;
            if (DateTime::TryParse(tmp->AsString(""), CultureInfo::InvariantCulture,
                                   DateTimeStyles::None, dt)) p->LastLogin = dt;
        }
        if (v->ObjValue->TryGetValue("createdAt", tmp)) {
            DateTime dt;
            if (DateTime::TryParse(tmp->AsString(""), CultureInfo::InvariantCulture,
                                   DateTimeStyles::None, dt)) p->CreatedAt = dt;
        }
        return p;
    }

    Player^ DatabaseManager::LoadPlayerByIdOrName(String^ idOrName) {
        Player^ byName = LoadPlayer(idOrName);
        if (byName != nullptr) return byName;
        if (String::IsNullOrEmpty(idOrName)) return nullptr;

        for each (Player^ p in ListPlayers()) {
            if (p == nullptr) continue;
            if (!String::IsNullOrEmpty(p->Id) &&
                String::Equals(p->Id, idOrName, StringComparison::OrdinalIgnoreCase)) return p;
            if (!String::IsNullOrEmpty(p->Name) &&
                String::Equals(p->Name, idOrName, StringComparison::OrdinalIgnoreCase)) return p;
        }
        return nullptr;
    }

    bool DatabaseManager::PlayerExists(String^ name) {
        return File::Exists(PlayerFile(name));
    }

    bool DatabaseManager::IsValidNickname(String^ name, String^% errorKey) {
        errorKey = "";
        if (String::IsNullOrWhiteSpace(name)) { errorKey = "nickname_too_short"; return false; }
        String^ n = name->Trim();
        if (n->Length < 2) { errorKey = "nickname_too_short"; return false; }
        if (n->Length > 32) { errorKey = "nickname_too_long"; return false; }
        for each (wchar_t c in n) {
            if (Char::IsControl(c)) { errorKey = "nickname_invalid"; return false; }
            if (c == L'/' || c == L'\\' || c == L':' || c == L'*' || c == L'?' ||
                c == L'\"' || c == L'<' || c == L'>' || c == L'|') {
                // В нике можно использовать разные языки, цифры, пробелы, эмодзи и символы,
                // но системные path-разделители запрещаем, чтобы не ломать экспорт/логирование.
                errorKey = "nickname_invalid";
                return false;
            }
        }
        return true;
    }

    bool DatabaseManager::IsNicknameTaken(String^ name) {
        return IsNicknameTaken(name, nullptr);
    }

    bool DatabaseManager::IsNicknameTaken(String^ name, String^ exceptCurrentName) {
        if (String::IsNullOrEmpty(name)) return false;
        String^ targetNorm = NormalizeName(name);
        String^ targetLegacyNorm = LegacyNormalizeName(name);
        String^ exceptNorm = String::IsNullOrEmpty(exceptCurrentName)
            ? "" : NormalizeName(exceptCurrentName);
        String^ exceptLegacyNorm = String::IsNullOrEmpty(exceptCurrentName)
            ? "" : LegacyNormalizeName(exceptCurrentName);

        String^ dir = Path::Combine(_root, "players");
        if (!Directory::Exists(dir)) return false;

        for each (String^ file in Directory::GetFiles(dir, "*.json")) {
            String^ fn = Path::GetFileNameWithoutExtension(file);
            if (fn->EndsWith(".progress") || fn->EndsWith(".achievements")) continue;
            // Игнорируем регистр и не считаем "своё" имя дубликатом.
            String^ fnLower = fn->ToLowerInvariant();
            if (fnLower == exceptNorm || fnLower == exceptLegacyNorm) continue;

            // Сравниваем по нормализованному имени файла, но также — по полю "name"
            // в JSON (на случай если в файле хранится оригинальная капитализация
            // с пробелами / unicode).
            if (fnLower == targetNorm || fnLower == targetLegacyNorm) return true;

            try {
                JsonValue^ v = JsonReader::ParseFile(file);
                if (v != nullptr && v->IsObject()) {
                    JsonValue^ tmp = nullptr;
                    if (v->ObjValue->TryGetValue("name", tmp)) {
                        String^ inFile = tmp->AsString("");
                        if (!String::IsNullOrEmpty(inFile) &&
                            String::Equals(inFile->Trim(), name->Trim(),
                                           StringComparison::OrdinalIgnoreCase)) {
                            return true;
                        }
                    }
                }
            } catch (...) { /* битый файл — пропускаем */ }
        }
        return false;
    }

    bool DatabaseManager::RenamePlayer(String^ oldName, String^ newName) {
        if (String::IsNullOrEmpty(oldName) || String::IsNullOrEmpty(newName)) return false;
        if (String::Equals(oldName, newName, StringComparison::Ordinal)) {
            // Тот же ник, ничего не делаем.
            return true;
        }
        // Проверка уникальности (исключая старое имя, чтобы можно было только
        // поменять регистр).
        if (IsNicknameTaken(newName, oldName)) return false;

        String^ playersDir = Path::Combine(_root, "players");
        if (!Directory::Exists(playersDir)) return false;

        String^ oldNorm = NormalizeName(oldName);
        String^ oldLegacyNorm = LegacyNormalizeName(oldName);
        String^ newNorm = NormalizeName(newName);

        // Переносим файлы по маске "<old_norm>(.*)\.json" и старому legacy-формату
        // (включая .progress.json и .achievements.json).
        try {
            for each (String^ file in Directory::GetFiles(playersDir, "*.json")) {
                String^ fn = Path::GetFileName(file);
                String^ fnLower = fn->ToLowerInvariant();
                String^ prefix = oldNorm->ToLowerInvariant();
                String^ legacyPrefix = oldLegacyNorm->ToLowerInvariant();
                bool modernMatch = fnLower->StartsWith(prefix);
                bool legacyMatch = fnLower->StartsWith(legacyPrefix);
                if (!modernMatch && !legacyMatch) continue;
                int prefixLen = modernMatch ? oldNorm->Length : oldLegacyNorm->Length;
                String^ suffix = fn->Substring(prefixLen);
                String^ target = Path::Combine(playersDir, newNorm + suffix);
                if (File::Exists(target)) File::Delete(target);
                File::Move(file, target);
            }
        } catch (Exception^ ex) {
            System::Diagnostics::Debug::WriteLine("RenamePlayer: ошибка переноса файлов: " + ex->Message);
            return false;
        }

        // Обновляем имя в основном JSON.
        Player^ p = LoadPlayer(newName);
        if (p != nullptr) {
            p->Name = newName;
            SavePlayer(p);
        }

        // Обновляем ключи (playerId) в leaderboard.json. Внутри файла структура:
        //   { "<lbType>": { "<playerId>": value, ... }, ... }
        // и playerId — это исходное имя игрока (см. PlayerProgress::Save).
        // Переписываем все вхождения ключа со старого имени на новое.
        try {
            String^ lbPath = LeaderboardFile();
            if (File::Exists(lbPath)) {
                JsonValue^ root = JsonReader::ParseFile(lbPath);
                if (root != nullptr && root->IsObject()) {
                    StringBuilder^ sb = gcnew StringBuilder();
                    sb->Append("{\n");
                    bool firstT = true;
                    for each (KeyValuePair<String^, JsonValue^> kv in root->ObjValue) {
                        if (!kv.Value->IsObject()) continue;
                        if (!firstT) sb->Append(",\n");
                        firstT = false;
                        sb->AppendFormat("  \"{0}\": {{\n", JsEsc(kv.Key));
                        bool firstP = true;
                        for each (KeyValuePair<String^, JsonValue^> kv2 in kv.Value->ObjValue) {
                            String^ key = kv2.Key;
                            if (String::Equals(key, oldName, StringComparison::OrdinalIgnoreCase)) {
                                key = newName;
                            }
                            if (!firstP) sb->Append(",\n");
                            firstP = false;
                            sb->AppendFormat("    \"{0}\": {1}",
                                JsEsc(key), (int)kv2.Value->NumValue);
                        }
                        sb->Append("\n  }");
                    }
                    sb->Append("\n}\n");
                    WriteJson(lbPath, sb->ToString());
                }
            }
        } catch (Exception^ ex) {
            System::Diagnostics::Debug::WriteLine("RenamePlayer: ошибка обновления leaderboard.json: " + ex->Message);
        }
        return true;
    }

    List<Player^>^ DatabaseManager::ListPlayers() {
        List<Player^>^ list = gcnew List<Player^>();
        String^ dir = Path::Combine(_root, "players");
        if (!Directory::Exists(dir)) return list;
        for each (String^ file in Directory::GetFiles(dir, "*.json")) {
            String^ name = Path::GetFileNameWithoutExtension(file);
            if (name->EndsWith(".progress") || name->EndsWith(".achievements")) continue;
            Player^ p = LoadPlayer(name);
            if (p != nullptr) list->Add(p);
        }
        return list;
    }

    // ----------------- Lesson progress -----------------
    void DatabaseManager::SaveLessonProgress(String^ playerId, String^ lessonId, bool completed) {
        HashSet<String^>^ set = LoadCompletedLessons(playerId);
        if (completed) set->Add(lessonId);
        else set->Remove(lessonId);

        StringBuilder^ sb = gcnew StringBuilder();
        sb->Append("{\n  \"completedLessons\": [\n");
        bool first = true;
        for each (String^ id in set) {
            if (!first) sb->Append(",\n");
            sb->AppendFormat("    \"{0}\"", JsEsc(id));
            first = false;
        }
        sb->Append("\n  ]\n}\n");
        WriteJson(ProgressFile(playerId), sb->ToString());
    }

    HashSet<String^>^ DatabaseManager::LoadCompletedLessons(String^ playerId) {
        HashSet<String^>^ result = gcnew HashSet<String^>(StringComparer::Ordinal);
        String^ path = ProgressFile(playerId);
        if (!File::Exists(path)) return result;
        JsonValue^ v = JsonReader::ParseFile(path);
        JsonValue^ arr = nullptr;
        if (v->IsObject() && v->ObjValue->TryGetValue("completedLessons", arr) && arr->IsArray()) {
            for each (JsonValue^ x in arr->ArrValue) result->Add(x->AsString(""));
        }
        return result;
    }

    // ----------------- Quiz/Practice results (агрегаты в leaderboard) -----------------
    void DatabaseManager::SaveQuizResult(String^ playerId, String^ quizId, int score, int maxScore, int timeSeconds) {
        // Простейшая запись в файл результатов
        String^ path = Path::Combine(_root, "players", NormalizeName(playerId) + ".quizzes.txt");
        String^ line = String::Format("{0}\t{1}\t{2}\t{3}\t{4}\n",
            DateTime::UtcNow.ToString("o", CultureInfo::InvariantCulture), quizId, score, maxScore, timeSeconds);
        File::AppendAllText(path, line, gcnew UTF8Encoding(true));

        if (score == maxScore && maxScore > 0) {
            UpdateLeaderboard(playerId, LeaderboardType::PERFECT_SCORES, 1);
        }
        if (timeSeconds > 0) {
            UpdateLeaderboard(playerId, LeaderboardType::SPEED_QUIZ, timeSeconds);
        }
    }

    void DatabaseManager::SavePracticeResult(String^ playerId, String^ practiceId, bool success, int timeSeconds, int hintsUsed) {
        String^ path = Path::Combine(_root, "players", NormalizeName(playerId) + ".practices.txt");
        String^ line = String::Format("{0}\t{1}\t{2}\t{3}\t{4}\n",
            DateTime::UtcNow.ToString("o", CultureInfo::InvariantCulture), practiceId,
            success ? "ok" : "fail", timeSeconds, hintsUsed);
        File::AppendAllText(path, line, gcnew UTF8Encoding(true));
        if (success && timeSeconds > 0)
            UpdateLeaderboard(playerId, LeaderboardType::SPEED_PRACTICE, timeSeconds);
    }

    // ----------------- Leaderboard -----------------
    static String^ LbTypeToString(LeaderboardType t) {
        switch (t) {
            case LeaderboardType::GLOBAL_XP:          return "GLOBAL_XP";
            case LeaderboardType::SPEED_QUIZ:         return "SPEED_QUIZ";
            case LeaderboardType::SPEED_PRACTICE:     return "SPEED_PRACTICE";
            case LeaderboardType::PERFECT_SCORES:     return "PERFECT_SCORES";
            case LeaderboardType::STREAK_DAYS:        return "STREAK_DAYS";
            case LeaderboardType::CPP_MASTERS:        return "CPP_MASTERS";
            case LeaderboardType::PYTHON_MASTERS:     return "PYTHON_MASTERS";
            case LeaderboardType::JAVA_MASTERS:       return "JAVA_MASTERS";
            case LeaderboardType::JAVASCRIPT_MASTERS: return "JAVASCRIPT_MASTERS";
            case LeaderboardType::TYPESCRIPT_MASTERS: return "TYPESCRIPT_MASTERS";
            case LeaderboardType::SWIFT_MASTERS:      return "SWIFT_MASTERS";
            case LeaderboardType::KOTLIN_MASTERS:     return "KOTLIN_MASTERS";
            case LeaderboardType::FLUTTER_MASTERS:    return "FLUTTER_MASTERS";
            case LeaderboardType::GO_MASTERS:         return "GO_MASTERS";
            case LeaderboardType::PHP_MASTERS:        return "PHP_MASTERS";
        }
        return "GLOBAL_XP";
    }

    void DatabaseManager::UpdateLeaderboard(String^ playerId, LeaderboardType type, int value) {
        String^ path = LeaderboardFile();
        Dictionary<String^, Dictionary<String^, int>^>^ data
            = gcnew Dictionary<String^, Dictionary<String^, int>^>();

        if (File::Exists(path)) {
            JsonValue^ root = JsonReader::ParseFile(path);
            if (root->IsObject()) {
                for each (KeyValuePair<String^, JsonValue^> kv in root->ObjValue) {
                    if (!kv.Value->IsObject()) continue;
                    Dictionary<String^, int>^ inner = gcnew Dictionary<String^, int>();
                    for each (KeyValuePair<String^, JsonValue^> kv2 in kv.Value->ObjValue) {
                        inner[kv2.Key] = (int)kv2.Value->NumValue;
                    }
                    data[kv.Key] = inner;
                }
            }
        }

        String^ tKey = LbTypeToString(type);
        if (!data->ContainsKey(tKey)) data[tKey] = gcnew Dictionary<String^, int>();

        bool isMin = (type == LeaderboardType::SPEED_QUIZ || type == LeaderboardType::SPEED_PRACTICE);
        int existing;
        if (data[tKey]->TryGetValue(playerId, existing)) {
            if (isMin) data[tKey][playerId] = Math::Min(existing, value);
            else if (type == LeaderboardType::PERFECT_SCORES) data[tKey][playerId] = existing + value;
            else data[tKey][playerId] = Math::Max(existing, value);
        } else {
            data[tKey][playerId] = value;
        }

        // сохраняем
        StringBuilder^ sb = gcnew StringBuilder();
        sb->Append("{\n");
        bool firstT = true;
        for each (KeyValuePair<String^, Dictionary<String^, int>^> kv in data) {
            if (!firstT) sb->Append(",\n");
            firstT = false;
            sb->AppendFormat("  \"{0}\": {{\n", JsEsc(kv.Key));
            bool firstP = true;
            for each (KeyValuePair<String^, int> kv2 in kv.Value) {
                if (!firstP) sb->Append(",\n");
                firstP = false;
                sb->AppendFormat("    \"{0}\": {1}", JsEsc(kv2.Key), kv2.Value);
            }
            sb->Append("\n  }");
        }
        sb->Append("\n}\n");
        WriteJson(path, sb->ToString());
    }

    List<LeaderboardEntry^>^ DatabaseManager::GetLeaderboard(LeaderboardType type, String^ /*period*/) {
        List<LeaderboardEntry^>^ out_list = gcnew List<LeaderboardEntry^>();
        String^ path = LeaderboardFile();
        if (!File::Exists(path)) return out_list;
        JsonValue^ root = JsonReader::ParseFile(path);
        if (!root->IsObject()) return out_list;
        JsonValue^ inner = nullptr;
        if (!root->ObjValue->TryGetValue(LbTypeToString(type), inner) || !inner->IsObject())
            return out_list;

        bool ascending = (type == LeaderboardType::SPEED_QUIZ || type == LeaderboardType::SPEED_PRACTICE);

        for each (KeyValuePair<String^, JsonValue^> kv in inner->ObjValue) {
            LeaderboardEntry^ e = gcnew LeaderboardEntry();
            e->PlayerId = kv.Key;
            e->Value = (int)kv.Value->NumValue;
            // Подгружаем имя/аватар/уровень
            Player^ p = LoadPlayerByIdOrName(kv.Key);
            if (p != nullptr) {
                e->PlayerName = p->Name;
                e->AvatarId = p->AvatarId;
                e->AvatarPath = p->AvatarPath;
                e->Level = p->Level;
            } else {
                e->PlayerName = kv.Key;
                e->AvatarId = 0;
                e->AvatarPath = "";
            }
            out_list->Add(e);
        }

        // Сортируем (по возрастанию для скоростных, иначе по убыванию)
        if (ascending) {
            out_list->Sort(gcnew Comparison<LeaderboardEntry^>(
                &DatabaseManager::CompareAscending));
        } else {
            out_list->Sort(gcnew Comparison<LeaderboardEntry^>(
                &DatabaseManager::CompareDescending));
        }

        for (int i = 0; i < out_list->Count; i++) {
            out_list[i]->Rank = i + 1;
            if (i == 0) out_list[i]->Badge = "gold";
            else if (i == 1) out_list[i]->Badge = "silver";
            else if (i == 2) out_list[i]->Badge = "bronze";
            else out_list[i]->Badge = "none";
        }
        return out_list;
    }

    // ----------------- Achievements -----------------
    void DatabaseManager::UnlockAchievement(String^ playerId, String^ achievementId) {
        HashSet<String^>^ set = GetUnlockedAchievements(playerId);
        if (!set->Add(achievementId)) return;
        StringBuilder^ sb = gcnew StringBuilder();
        sb->Append("{\n  \"unlocked\": [\n");
        bool first = true;
        for each (String^ id in set) {
            if (!first) sb->Append(",\n");
            sb->AppendFormat("    \"{0}\"", JsEsc(id));
            first = false;
        }
        sb->Append("\n  ]\n}\n");
        WriteJson(AchievementsFile(playerId), sb->ToString());
    }

    HashSet<String^>^ DatabaseManager::GetUnlockedAchievements(String^ playerId) {
        HashSet<String^>^ result = gcnew HashSet<String^>(StringComparer::Ordinal);
        String^ path = AchievementsFile(playerId);
        if (!File::Exists(path)) return result;
        JsonValue^ v = JsonReader::ParseFile(path);
        JsonValue^ arr = nullptr;
        if (v->IsObject() && v->ObjValue->TryGetValue("unlocked", arr) && arr->IsArray()) {
            for each (JsonValue^ x in arr->ArrValue) result->Add(x->AsString(""));
        }
        return result;
    }

    // ----------------- Settings (key/value) -----------------
    static String^ SettingsPath() {
        return Path::Combine(DatabaseManager::Instance->DataRoot, "settings.json");
    }

    static Dictionary<String^, String^>^ LoadSettings() {
        Dictionary<String^, String^>^ d = gcnew Dictionary<String^, String^>(StringComparer::Ordinal);
        String^ path = SettingsPath();
        if (!File::Exists(path)) return d;
        try {
            JsonValue^ v = JsonReader::ParseFile(path);
            if (v != nullptr && v->IsObject()) {
                for each (KeyValuePair<String^, JsonValue^> kv in v->ObjValue) {
                    d[kv.Key] = kv.Value->AsString("");
                }
            }
        } catch (...) {}
        return d;
    }

    static void WriteSettings(Dictionary<String^, String^>^ d) {
        StringBuilder^ sb = gcnew StringBuilder();
        sb->Append("{\n");
        bool first = true;
        for each (KeyValuePair<String^, String^> kv in d) {
            if (!first) sb->Append(",\n");
            sb->AppendFormat("  \"{0}\": \"{1}\"", JsEsc(kv.Key), JsEsc(kv.Value));
            first = false;
        }
        sb->Append("\n}\n");
        WriteJson(SettingsPath(), sb->ToString());
    }

    String^ DatabaseManager::GetSetting(String^ key) {
        return GetSetting(key, "");
    }

    String^ DatabaseManager::GetSetting(String^ key, String^ defaultValue) {
        Dictionary<String^, String^>^ d = LoadSettings();
        String^ v;
        if (d->TryGetValue(key, v)) return v;
        return defaultValue;
    }

    void DatabaseManager::SetSetting(String^ key, String^ value) {
        Dictionary<String^, String^>^ d = LoadSettings();
        d[key] = value == nullptr ? "" : value;
        WriteSettings(d);
    }

    bool DatabaseManager::HasSetting(String^ key) {
        return LoadSettings()->ContainsKey(key);
    }

    void DatabaseManager::DeleteSetting(String^ key) {
        Dictionary<String^, String^>^ d = LoadSettings();
        if (d->Remove(key)) WriteSettings(d);
    }
}
