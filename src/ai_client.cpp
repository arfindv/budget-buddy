// Owner: Data Structures
#include "ai_client.h"
#include <cstdio>   
#include <cstdlib>  
#include <fstream>   
#include <string>

static const char* DEFAULT_URL ="https://generativelanguage.googleapis.com/v1beta/openai/chat/completions";
static const char* DEFAULT_MODEL = "gemini-3.5-flash-lite";
static const char* REQUEST_FILE = "ai_request.json";    // сюди кладемо запит
static const char* RESPONSE_FILE = "ai_response.json";  // сюди curl кладе відповідь

// Повертає значення змінної середовища або запасне значення, якщо змінної немає.
static std::string envOr(const char* name, const char* fallback) {
    const char* value = std::getenv(name);
    if (value == nullptr || value[0] == '\0') {
        return std::string(fallback);
    }
    return std::string(value);
}

static bool isSafeToken(const std::string& s) {
    if (s.empty()) return false;
    for (std::string::size_type i = 0; i < s.size(); ++i) {
        char c = s[i];
        bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
                c == '-' || c == '_' || c == '.' || c == '/' || c == ':';
        if (!ok) return false;
    }
    return true;
}

// Робить текст безпечним для вставки в JSON-рядок: екранує лапки, зворотний слеш і керівні символи.
static std::string jsonEscape(const std::string& s) {
    const char* digits = "0123456789abcdef";
    std::string out;
    for (std::string::size_type i = 0; i < s.size(); ++i) {
        char c = s[i];
        unsigned char code = static_cast<unsigned char>(c);
        if (c == '"') {
            out += "\\\"";
        } else if (c == '\\') {
            out += "\\\\";
        } else if (c == '\n') {
            out += "\\n";
        } else if (c == '\r') {
            out += "\\r";
        } else if (c == '\t') {
            out += "\\t";
        } else if (code < 0x20) {           // інші керівні символи
            out += "\\u00";
            out += digits[code >> 4];
            out += digits[code & 0x0F];
        } else {
            out += c;                       // звичайні символи (і українські байти UTF-8) йдуть як є
        }
    }
    return out;
}

// Дописує до рядка один символ Unicode у вигляді байтів UTF-8.
static void appendUtf8(std::string& out, unsigned int cp) {
    if (cp < 0x80) {                        // 1 байт: звичайна латиниця
        out += static_cast<char>(cp);
    } else if (cp < 0x800) {                // 2 байти: кирилиця тощо
        out += static_cast<char>(0xC0 | (cp >> 6));
        out += static_cast<char>(0x80 | (cp & 0x3F));
    } else if (cp >= 0xD800 && cp <= 0xDFFF) {
        out += '?';                         // пропускаємо смайлики
    } else {                                // 3 байти
        out += static_cast<char>(0xE0 | (cp >> 12));
        out += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
        out += static_cast<char>(0x80 | (cp & 0x3F));
    }
}

// Шукає у JSON-відповіді поле "content" і розкодовує його текст у out.
static bool extractContent(const std::string& json, std::string& out) {
    const std::string key = "\"content\"";
    std::string::size_type pos = json.find(key);
    if (pos == std::string::npos) return false;     
    pos += key.size();

    while (pos < json.size() &&
        (json[pos] == ' ' || json[pos] == ':' || json[pos] == '\n' || json[pos] == '\r' || json[pos] == '\t')) {
        ++pos;
    }
    if (pos >= json.size() || json[pos] != '"') return false;  
    ++pos;                                                

    out.clear();
    while (pos < json.size()) {
        char c = json[pos];
        if (c == '"') return true;// закривальна лапка — текст закінчився
        if (c != '\\') {                       
            out += c;
            ++pos;
            continue;
        }
        ++pos;
        if (pos >= json.size()) return false;
        char e = json[pos];
        if (e == 'n') {
            out += '\n';
        } else if (e == 't') {
            out += '\t';
        } else if (e == 'r') {
        } else if (e == 'u') {                      
            if (pos + 4 >= json.size()) return false;
            unsigned int cp = 0;
            for (int k = 1; k <= 4; ++k) {
                char h = json[pos + k];
                cp = cp * 16;
                if (h >= '0' && h <= '9') cp += static_cast<unsigned int>(h - '0');
                else if (h >= 'a' && h <= 'f') cp += static_cast<unsigned int>(h - 'a' + 10);
                else if (h >= 'A' && h <= 'F') cp += static_cast<unsigned int>(h - 'A' + 10);
                else return false;
            }
            appendUtf8(out, cp);
            pos += 4;
        } else {
            out += e;                              
        }
        ++pos;
    }
    return false;                                 
}

// Записує текст у файл. Повертає false, якщо файл створити не вдалося.
static bool writeFile(const char* path, const std::string& text) {
    std::ofstream out(path, std::ios::binary);
    if (!out) return false;
    out << text;
    out.close();
    return !out.fail();
}

// Читає весь файл у рядок. Повертає false, якщо файл не відкрився.
static bool readFile(const char* path, std::string& text) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return false;
    text.clear();
    char ch;
    while (in.get(ch)) {
        text += ch;
    }
    return true;
}

bool askAI(const std::string& instructions, const std::string& userText,
    std::string& answer, std::string& error) {
    answer.clear();
    error.clear();

    // 1. Налаштування: ключ беремо зі змінної середовища, щоб він не потрапив у GitHub
    const char* keyFromEnv = std::getenv("AI_API_KEY");
    if (keyFromEnv == nullptr || keyFromEnv[0] == '\0') {
        error = "не задано змінну середовища AI_API_KEY (ключ від ШІ-сервісу).";
        return false;
    }
    std::string key = keyFromEnv;
    std::string url = envOr("AI_API_URL", DEFAULT_URL);
    std::string model = envOr("AI_MODEL", DEFAULT_MODEL);
    if (!isSafeToken(key) || !isSafeToken(url) || !isSafeToken(model)) {
        error = "AI_API_KEY, AI_API_URL або AI_MODEL містять недозволені символи.";
        return false;
    }

    // 2. Складаємо JSON-запит вручну
    std::string body = "{\"model\":\"" + jsonEscape(model) + "\",\"messages\":["
    "{\"role\":\"system\",\"content\":\"" + jsonEscape(instructions) + "\"},"
    "{\"role\":\"user\",\"content\":\"" + jsonEscape(userText) + "\"}]}";
    if (!writeFile(REQUEST_FILE, body)) {
        error = "не вдалося створити тимчасовий файл запиту.";
        return false;
    }

    // 3. Запускаємо curl: POST-запит з ключем; тіло береться з файлу; відповідь пишеться у файл
    std::string command = std::string("curl -s -S --max-time 60 -X POST \"") + url + "\"" +
    " -H \"Content-Type: application/json\"" +
    " -H \"Authorization: Bearer " + key + "\"" +
    " --data-binary @" + REQUEST_FILE +
    " -o " + RESPONSE_FILE;
    int code = std::system(command.c_str());

    // 4. Читаємо відповідь і одразу прибираємо тимчасові файли
    std::string response;
    bool haveResponse = (code == 0) && readFile(RESPONSE_FILE, response);
    std::remove(REQUEST_FILE);
    std::remove(RESPONSE_FILE);
    if (!haveResponse) {
        error = "не вдалося зв'язатися з ШІ. Перевір інтернет і чи встановлено curl.";
        return false;
    }

    // 5. Дістаємо текст відповіді з JSON
    if (!extractContent(response, answer) || answer.empty()) {
        error = "ШІ не повернув текст. Відповідь сервера: " + response.substr(0, 300);
        return false;
    }
    return true;
}