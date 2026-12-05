// Tohle cele napsal gemini-3.5-flash-lite !!!
#include <cstdlib>
#include <curl/curl.h>
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

using json = nlohmann::json;

// Callback funkce pro libcurl, která sbírá příchozí data do std::string
size_t WriteCallback(void *contents, size_t size, size_t nmemb,
                     std::string *userp) {
  size_t totalSize = size * nmemb;
  userp->append((char *)contents, totalSize);
  return totalSize;
}

// Funkce pro zalogování dotazu a odpovědi do souboru
void logToFile(const std::string &query, const std::string &response) {
  std::string logPath = "gemini_cli.log"; // fallback
  const char *homeDir = std::getenv("HOME");
  if (homeDir) {
    logPath = std::string(homeDir) + "/askg.log";
  }

  std::ofstream logFile(logPath, std::ios::app);
  if (logFile.is_open()) {
    logFile << "[Question]: " << query << "\n";
    logFile << "[Answer]: " << response << "\n";
    logFile << "----------------------------------------\n";
  }
}

int main(int argc, char *argv[]) {
  // Kontrola, zda uživatel zadal nějaký dotaz
  if (argc < 2) {
    std::cerr << "Usage: askg <your question>\n";
    return 1;
  }

  // 1. Spojení argumentů příkazové řádky oddělených mezerou do jednoho stringu
  std::string query = "";
  for (int i = 1; i < argc; ++i) {
    query += argv[i];
    if (i < argc - 1)
      query += " ";
  }

  // 2. Načtení API klíče z proměnné prostředí
  const char *envKey = std::getenv("GEMINI_API_KEY");
  if (!envKey) {
    std::cerr << "Error: Environment variable GEMINI_API_KEY not set.\n";
    std::cerr << "Set it with: export GEMINI_API_KEY=your_google_api_key\n";
    return 1;
  }
  std::string apiKey(envKey);

  // 3. Sestavení JSON payloadu pomocí nlohmann/json (včetně system instruction
  // pro stručnost)
  json payload = {
      {"system_instruction",
       {{"parts",
         {{{"text",
            "You are a concise terminal assistant. Provide extremely brief, "
            "factual, and direct answers without conversational filler, "
            "pleasantries, or unnecessary introductory/concluding text. "
            "Minimize markdown formatting unless strictly required for code "
            "blocks or core clarity."}}}}}},
      {"contents", {{{"parts", {{{"text", query}}}}}}}};
  std::string payloadStr = payload.dump();

  // 4. Inicializace a konfigurace libcurl
  CURL *curl = curl_easy_init();
  std::string responseString = "";

  if (!curl) {
    std::cerr << "Error: Cannot initialize curl.\n";
    return 1;
  }

  // Načtení modelu z proměnné prostředí (s fallbackem)
  const char *envModel = std::getenv("GEMINI_MODEL");
  std::string modelName = envModel ? envModel : "gemini-3.5-flash-lite";

  std::string url = "https://generativelanguage.googleapis.com/v1beta/models/" +
                    modelName + ":generateContent?key=" + apiKey;

  struct curl_slist *headers = nullptr;
  headers = curl_slist_append(headers, "Content-Type: application/json");

  curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
  curl_easy_setopt(curl, CURLOPT_POSTFIELDS, payloadStr.c_str());
  curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, &responseString);

  // Provedení HTTPS požadavku
  CURLcode res = curl_easy_perform(curl);

  if (res != CURLE_OK) {
    std::cerr << "Network error (curl): " << curl_easy_strerror(res) << "\n";
    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
    return 1;
  }

  // Úklid cURL struktur
  curl_slist_free_all(headers);
  curl_easy_cleanup(curl);

  // 5. Parsování odpovědi přes nlohmann/json
  std::string answer = "Error: Cannot process API response.";
  try {
    json respJson = json::parse(responseString);

    // Bezpečné vytažení textu z vnořené struktury Gemini API
    if (respJson.contains("candidates") && !respJson["candidates"].empty()) {
      auto &candidate = respJson["candidates"][0];
      if (candidate.contains("content") &&
          candidate["content"].contains("parts") &&
          !candidate["content"]["parts"].empty()) {
        answer = candidate["content"]["parts"][0]["text"];
      }
    } else if (respJson.contains("error")) {
      answer = "API Error: " + respJson["error"]["message"].get<std::string>();
    }
  } catch (const json::parse_error &e) {
    answer = "Error parsing json: " + std::string(e.what());
  }

  // 6. Výsledek ven do terminálu
  std::cout << answer << "\n";

  // 7. Zápis do logu
  logToFile(query, answer);

  return 0;
}
