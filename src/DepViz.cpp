#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <cstdlib>  // для system() - вызов команд системы
#include <algorithm>

using namespace std;

// Класс для работы с config.ini
class ConfigParser {
private:
    map<string, string> config;  // храним параметры как ключ-значение

public:
    // Загрузка config.ini файла
    void loadConfig(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            throw runtime_error("Error: Cannot open configuration file " + filename);
        }
        
        string line;
        while (getline(file, line)) {
            // Пропускаем пустые строки и комментарии
            if (line.empty() || line[0] == '#') continue;
            
            // Ищем знак = для разделения ключа и значения
            size_t equals_pos = line.find('=');
            if (equals_pos == string::npos) {
                throw runtime_error("Error: Invalid format in configuration file: " + line);
            }
            
            // Разделяем строку на ключ и значение
            string key = line.substr(0, equals_pos);
            string value = line.substr(equals_pos + 1);
            
            // Убираем лишние пробелы
            key.erase(0, key.find_first_not_of(" \t"));
            key.erase(key.find_last_not_of(" \t") + 1);
            value.erase(0, value.find_first_not_of(" \t"));
            value.erase(value.find_last_not_of(" \t") + 1);
            
            if (key.empty()) {
                throw runtime_error("Error: Empty key in configuration file");
            }
            
            // Сохраняем в map
            config[key] = value;
        }
        file.close();
    }
    
    // Получить строковое значение параметра
    string getString(const string& key) const {
        auto it = config.find(key);
        if (it == config.end()) {
            throw runtime_error("Error: Parameter '" + key + "' not found in configuration file");
        }
        return it->second;
    }
    
    // Получить числовое значение параметра
    int getInt(const string& key) const {
        string value = getString(key);
        try {
            return stoi(value);  // преобразуем строку в число
        } catch (const exception& e) {
            throw runtime_error("Error: Cannot convert parameter '" + key + "' to number: " + value);
        }
    }
    
    // Получить булево значение параметра
    bool getBool(const string& key) const {
        string value = getString(key);
        // Проверяем разные варианты написания true/false
        if (value == "true" || value == "yes" || value == "on" || value == "1") {
            return true;
        } else if (value == "false" || value == "no" || value == "off" || value == "0") {
            return false;
        } else {
            throw runtime_error("Error: Cannot convert parameter '" + key + "' to boolean: " + value);
        }
    }
    
    // Получить все параметры (для вывода)
    const map<string, string>& getAllParameters() const {
        return config;
    }
};

// Класс для получения зависимостей из интернета
class NuGetDependencyFetcher {
private:
    string packageName;
    string version;
    string repositoryUrl;
    bool testMode;

public:
    // Конструктор - сохраняем параметры из config.ini
    NuGetDependencyFetcher(const string& pkgName, const string& ver, 
                          const string& repoUrl, bool test)
        : packageName(pkgName), version(ver), repositoryUrl(repoUrl), testMode(test) {}

    // Главный метод - получить зависимости пакета
    vector<pair<string, string>> getDirectDependencies() {
        if (testMode) {
            // ТЕСТОВЫЙ РЕЖИМ
            cout << "Test mode: using test data" << endl;
            return getTestDependencies();
        } else {
            // РЕАЛЬНЫЙ РЕЖИМ
            cout << "Real mode: getting data from NuGet repository" << endl;
            return downloadDependenciesFromNuGet();
        }
    }

private:
    // Тестовые данные - если test_mode = true или если нет интернета
    vector<pair<string, string>> getTestDependencies() {
        if (packageName == "Newtonsoft.Json") {
            return {}; // Нет зависимостей
        }
        else if (packageName == "Microsoft.Extensions.DependencyInjection") {
        return {
            {"Microsoft.Bcl.AsyncInterfaces", "10.0.0-rc.2.25502.107"},
            {"Microsoft.Extensions.DependencyInjection.Abstractions", "10.0.0-rc.2.25502.107"},
            {"System.Threading.Tasks.Extensions", "4.6.3"}
        };
        }
        else if (packageName == "Microsoft.EntityFrameworkCore.SqlServer") {
            return {
                {"Microsoft.Data.SqlClient", "6.1.1"},
                {"Microsoft.EntityFrameworkCore.Relational", "10.0.0-rc.2.25502.107"},
                {"Microsoft.Extensions.Caching.Memory", "10.0.0-rc.2.25502.107"},
                {"Microsoft.Extensions.Configuration.Abstractions", "10.0.0-rc.2.25502.107"},
                {"Microsoft.Extensions.Logging", "10.0.0-rc.2.25502.107"}
            };
        }
        else {
            // Для неизвестных пакетов - базовые системные зависимости
            return {
                {"System.Runtime", "4.3.1"},
                {"System.Collections", "4.3.0"}
            };
        }
    }

    // Скачать реальные зависимости из интернета
    vector<pair<string, string>> downloadDependenciesFromNuGet() {
        vector<pair<string, string>> dependencies;
        
        string lowerPackageName = packageName;
        transform(lowerPackageName.begin(), lowerPackageName.end(), lowerPackageName.begin(), ::tolower);
        string nuspecUrl;
        if (repositoryUrl.find("api.nuget.org") != string::npos) {
            // NuGet v3 API - стандартный формат
            nuspecUrl = "https://api.nuget.org/v3-flatcontainer/" + 
                   lowerPackageName + "/" + version + "/" + 
                   lowerPackageName + ".nuspec";
        } else {
            // Другие репозитории - используем как есть
            nuspecUrl = repositoryUrl;
        }
        
        cout << "Trying to download real data from NuGet..." << endl;
        cout << "URL: " << nuspecUrl << endl;
        
        // Скачиваем файл через curl
        string command = "curl -s \"" + nuspecUrl + "\" > temp_package.xml 2>nul";
        int result = system(command.c_str());
        
        // Если curl не сработал - используем тестовые данные
        if (result != 0) {
            cout << "X Cannot download from NuGet (network error)" << endl;
            cout << "-> Using test data for demonstration" << endl;
            return getTestDependencies();
        }
        
        // Читаем скачанный файл
        ifstream file("temp_package.xml");
        if (!file.is_open()) {
            cout << "X Cannot read downloaded file" << endl;
            cout << "-> Using test data for demonstration" << endl;
            return getTestDependencies();
        }
        
        string xmlContent;
        string line;
        while (getline(file, line)) {
            xmlContent += line + "\n";
        }
        file.close();
        
        // Убираем BOM (Byte Order Mark) если есть
        if (xmlContent.size() >= 3 && 
            (unsigned char)xmlContent[0] == 0xEF && 
            (unsigned char)xmlContent[1] == 0xBB && 
            (unsigned char)xmlContent[2] == 0xBF) {
            xmlContent = xmlContent.substr(3);
        }
        
        // Если NuGet вернул ошибку - используем тестовые данные
        if (xmlContent.find("<Error>") != string::npos) {
            cout << "X NuGet API error: package not found or API unavailable" << endl;
            cout << "-> Using test data for demonstration" << endl;
            return getTestDependencies();
        }
        
        // Если дошли сюда - значит получили валидный XML, парсим реальные данные
        dependencies = parseDependenciesFromXml(xmlContent);
        system("del temp_package.xml 2>nul");
        
        if (dependencies.empty()) {
            cout << "OK! Package downloaded successfully - no dependencies found" << endl;
        } else {
            cout << "OK! Package downloaded successfully - found " << dependencies.size() << " dependencies" << endl;
        }
        
        return dependencies;
    }

    // Найти зависимости в XML файле
    vector<pair<string, string>> parseDependenciesFromXml(const string& xmlContent) {
        map<string, string> uniqueDeps;
        
        // Ищем все теги <dependency в XML независимо от того где они находятся
        size_t pos = 0;
        while ((pos = xmlContent.find("<dependency", pos)) != string::npos) {
            // Ищем атрибут id="имя_пакета"
            size_t idStart = xmlContent.find("id=\"", pos);
            if (idStart == string::npos) {
                pos++;  // не нашли - идем дальше
                continue;
            }
            idStart += 4;  // пропускаем "id=\""
            
            // Ищем закрывающую кавычку
            size_t idEnd = xmlContent.find("\"", idStart);
            if (idEnd == string::npos) {
                pos++;
                continue;
            }
            
            // Вырезаем имя пакета
            string packageId = xmlContent.substr(idStart, idEnd - idStart);
            
            // Ищем атрибут version="версия"
            string packageVersion = "any";  // если версия не указана
            size_t versionStart = xmlContent.find("version=\"", idEnd);
            if (versionStart != string::npos) {
                versionStart += 9;  // пропускаем "version=\""
                size_t versionEnd = xmlContent.find("\"", versionStart);
                if (versionEnd != string::npos) {
                    packageVersion = xmlContent.substr(versionStart, versionEnd - versionStart);
                }
            }
            
            // Добавляем в map для устранения дубликатов
            uniqueDeps[packageId] = packageVersion;

            // Переходим к поиску следующей зависимости
            pos = idEnd;
        }

        // Преобразуем map в vector
        vector<pair<string, string>> dependencies;
        for (const auto& dep : uniqueDeps) {
            dependencies.push_back({dep.first, dep.second});
        }
        
        return dependencies;
    }
};

// Проверка параметров: true если параметры валидны, false если есть ошибки
bool demonstrateErrorHandling(ConfigParser& parser) {
    cout << "\n=== Parameter Validation ===" << endl;
    try {
        string packageName = parser.getString("package_name");
        cout << "+ Package name: " << packageName << endl;
        
        string repositoryUrl = parser.getString("repository_url");
        cout << "+ Repository URL: " << repositoryUrl << endl;
        
        // Проверка URL
        if (repositoryUrl.empty() || 
            (repositoryUrl.find("http://") != 0 && repositoryUrl.find("https://") != 0) ||
            repositoryUrl.find(".") == string::npos) {
            throw runtime_error("Invalid repository URL: must be a valid http/https URL with domain");
        }
        
        bool testMode = parser.getBool("test_mode");
        cout << "+ Test mode: " << (testMode ? "enabled" : "disabled") << endl;
        
        string version = parser.getString("version");
        cout << "+ Package version: " << version << endl;
        
        int maxDepth = parser.getInt("max_depth");
        cout << "+ Max depth: " << maxDepth << endl;
        
        string filter = parser.getString("filter");
        cout << "+ Filter: " << filter << endl;
        
        cout << "+ All parameters are valid" << endl;
        return true; // Все параметры валидны
        
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return false; // Есть ошибки
    }
}

// Вывод зависимостей
void printDependencies(const vector<pair<string, string>>& dependencies, 
                      const string& packageName, const string& version) {
    cout << "\n=== Direct Dependencies for " << packageName << " v" << version << " ===" << endl;
    
    if (dependencies.empty()) {
        cout << "This package has no dependencies" << endl;
    } else {
        // Выводим все зависимости в виде списка
        for (const auto& dep : dependencies) {
            cout << "-> " << dep.first << " v" << dep.second << endl;
        }
        cout << "Total dependencies: " << dependencies.size() << endl;
    }
    
    cout << "=====================================" << endl;
}

// Главная функция
int main() {
    ConfigParser parser;

    // Считываем имя файла у пользователя
    string filename;
    cout << "Enter configuration file name (e.g., ../examples/config.ini): ";
    getline(cin, filename);
    if (filename.empty()) {
        filename = "../examples/config.ini";
    }

    try {
        // 1. Загружаем настройки из config.ini
        parser.loadConfig(filename);
        
        // 2. ЭТАП 1: Проверяем параметры
        bool allValid = demonstrateErrorHandling(parser);
        
        // Если есть ошибки - останавливаем программу
        if (!allValid) {
            throw runtime_error("Configuration contains errors. Fix config file and try again.");
        }
        
        // 3. ЭТАП 2: Получаем и выводим зависимости
        cout << "\n=== Dependency Analysis ===" << endl;
        string packageName = parser.getString("package_name");
        string version = parser.getString("version");
        string repositoryUrl = parser.getString("repository_url");
        bool testMode = parser.getBool("test_mode");
        
        // Создаем сборщик зависимостей
        NuGetDependencyFetcher fetcher(packageName, version, repositoryUrl, testMode);
        
        // Получаем зависимости (из интернета или тестовые)
        vector<pair<string, string>> dependencies = fetcher.getDirectDependencies();
        
        // Выводим на экран
        printDependencies(dependencies, packageName, version);
        
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        system("pause");
        return 1;
    }
    
    system("pause");
    return 0;
}
