#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <stdexcept>
#include <cctype>

using namespace std;

// Класс для работы с конфигурационным файлом INI
class ConfigParser {
private:
    map<string, string> config; // Хранение параметров в виде ключ-значение

public:
    // Метод для загрузки конфигурации из файла
    void loadConfig(const string& filename) {
        ifstream file(filename);
        
        // Проверка существования файла
        if (!file.is_open()) {
            throw runtime_error("Error: Cannot open configuration file " + filename);
        }
        
        string line;
        while (getline(file, line)) {
            // Пропускаем пустые строки и комментарии
            if (line.empty() || line[0] == '#') {
                continue;
            }
            
            // Ищем позицию знака равенства
            size_t equals_pos = line.find('=');
            if (equals_pos == string::npos) {
                throw runtime_error("Error: Invalid format in configuration file: " + line);
            }
            
            // Извлекаем ключ и значение
            string key = line.substr(0, equals_pos);
            string value = line.substr(equals_pos + 1);
            
            // Удаляем пробелы в начале и конце
            key.erase(0, key.find_first_not_of(" \t"));
            key.erase(key.find_last_not_of(" \t") + 1);
            value.erase(0, value.find_first_not_of(" \t"));
            value.erase(value.find_last_not_of(" \t") + 1);
            
            // Проверяем, что ключ не пустой
            if (key.empty()) {
                throw runtime_error("Error: Empty key in configuration file");
            }
            
            // Сохраняем параметр
            config[key] = value;
        }
        
        file.close();
    }
    
    // Метод для получения строкового значения параметра
    string getString(const string& key) const {
        auto it = config.find(key);
        if (it == config.end()) {
            throw runtime_error("Error: Parameter '" + key + "' not found in configuration file");
        }
        return it->second;
    }
    
    // Метод для получения целочисленного значения параметра
    int getInt(const string& key) const {
        string value = getString(key);
        try {
            return stoi(value);
        } catch (const exception& e) {
            throw runtime_error("Error: Cannot convert parameter '" + key + "' to number: " + value);
        }
    }
    
    // Метод для получения булевого значения параметра
    bool getBool(const string& key) const {
        string value = getString(key);
        
        // Проверка булевых значений
        if (value == "true" || value == "yes" || value == "on" || value == "1" ||
            value == "TRUE" || value == "YES" || value == "ON") {
            return true;
        } else if (value == "false" || value == "no" || value == "off" || value == "0" ||
                   value == "FALSE" || value == "NO" || value == "OFF") {
            return false;
        } else {
            throw runtime_error("Error: Cannot convert parameter '" + key + "' to boolean: " + value);
        }
    }
    
    // Метод для получения всех параметров
    const map<string, string>& getAllParameters() const {
        return config;
    }
};

// Функция для вывода всех параметров
void printAllParameters(const ConfigParser& parser) {
    cout << "=== Configuration Parameters ===" << endl;
    
    // Получаем все параметры и выводим их
    const auto& params = parser.getAllParameters();
    for (const auto& param : params) {
        cout << param.first << " = " << param.second << endl;
    }
    
    cout << "================================" << endl;
}

// Функция для демонстрации обработки ошибок всех параметров
void demonstrateErrorHandling(ConfigParser& parser) {
    cout << "\n=== Parameter Validation ===" << endl;
    
    try {
        // Проверяем все обязательные параметры
        string packageName = parser.getString("package_name");
        cout << "+ Package name: " << packageName << endl;
        
        string repositoryUrl = parser.getString("repository_url");
        cout << "+ Repository URL: " << repositoryUrl << endl;
        
        bool testMode = parser.getBool("test_mode");
        cout << "+ Test mode: " << (testMode ? "enabled" : "disabled") << endl;
        
        string version = parser.getString("version");
        cout << "+ Package version: " << version << endl;
        
        int maxDepth = parser.getInt("max_depth");
        cout << "+ Max depth: " << maxDepth << endl;
        
        string filter = parser.getString("filter");
        cout << "+ Filter: " << filter << endl;
        
        cout << "+ All parameters are valid" << endl;
        
    } catch (const exception& e) {
        cerr << e.what() << endl;
    }
}

int main() {
    // Создаем парсер конфигурации
    ConfigParser parser;
    
    try {
        // Загружаем конфигурацию из файла
        parser.loadConfig("config.ini");
        
        // Выводим все параметры
        printAllParameters(parser);
        
        // Демонстрируем обработку ошибок
        demonstrateErrorHandling(parser);
        
    } catch (const exception& e) {
        // Обрабатываем возможные ошибки
        cerr << "Critical error: " << e.what() << endl;
        return 1;
    }
    
    system("pause");
    return 0;
}