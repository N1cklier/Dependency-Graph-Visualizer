#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <queue>
#include <set>
#include <cstdlib> 
#include <algorithm>

using namespace std;

// Структура для хранения информации о пакете
struct PackageInfo {
    string name;
    string version;
    int depth; 
    
    PackageInfo(const string& n, const string& v, int d = 0) 
        : name(n), version(v), depth(d) {}
};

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
            return stoi(value); 
        } catch (const exception& e) {
            throw runtime_error("Error: Cannot convert parameter '" + key + "' to number: " + value);
        }
    }
    
    // Получить булево значение параметра
    bool getBool(const string& key) const {
        string value = getString(key);

        if (value == "true" || value == "yes" || value == "on" || value == "1") {
            return true;
        } else if (value == "false" || value == "no" || value == "off" || value == "0") {
            return false;
        } else {
            throw runtime_error("Error: Cannot convert parameter '" + key + "' to boolean: " + value);
        }
    }
    
    // Получить все параметры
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

    // Получить прямые зависимости пакета
    vector<pair<string, string>> getDirectDependencies(const string& pkgName = "", const string& pkgVersion = "") {
        string currentPackage = pkgName.empty() ? packageName : pkgName;
        string currentVersion = pkgVersion.empty() ? version : pkgVersion;
        
        if (testMode) {
            return getTestDependencies(currentPackage, currentVersion);
        } else {
            return downloadDependenciesFromNuGet(currentPackage, currentVersion);
        }
    }

private:
    // Тестовые данные
    vector<pair<string, string>> getTestDependencies(const string& pkgName, const string& pkgVersion) {
        // Тестовый граф с циклическими зависимостями
        if (pkgName == "A") {
            return {{"B", "1.0"}, {"C", "1.0"}};
        }
        else if (pkgName == "B") {
            return {{"D", "1.0"}, {"E", "1.0"}};
        }
        else if (pkgName == "C") {
            return {{"E", "1.0"}, {"F", "1.0"}};
        }
        else if (pkgName == "D") {
            return {{"G", "1.0"}};
        }
        else if (pkgName == "E") {
            return {{"G", "1.0"}, {"H", "1.0"}};
        }
        else if (pkgName == "F") {
            return {{"H", "1.0"}};
        }
        else if (pkgName == "G") {
            return {{"I", "1.0"}};
        }
        else if (pkgName == "H") {
            return {}; // Нет зависимостей
        }
        else if (pkgName == "I") {
            return {{"J", "1.0"}}; // Циклическая зависимость
        }
        else if (pkgName == "J") {
            return {{"I", "1.0"}}; // Циклическая зависимость
        }
        // Для неизвестных пакетов - нет зависимостей
        return {};
    }

    // Загрузка реальных зависимостей
    vector<pair<string, string>> downloadDependenciesFromNuGet(const string& pkgName = "", const string& pkgVersion = "") {
        string currentPackage = pkgName.empty() ? packageName : pkgName;
        string currentVersion = pkgVersion.empty() ? version : pkgVersion;
        
        vector<pair<string, string>> dependencies;
        
        string lowerPackageName = currentPackage;
        transform(lowerPackageName.begin(), lowerPackageName.end(), lowerPackageName.begin(), ::tolower);
        string nuspecUrl;
        if (repositoryUrl.find("api.nuget.org") != string::npos) {
            // NuGet v3 API - стандартный формат
            nuspecUrl = "https://api.nuget.org/v3-flatcontainer/" + 
                   lowerPackageName + "/" + currentVersion + "/" + 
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
            return getTestDependencies(currentPackage, currentVersion);
        }
        
        // Читаем скачанный файл
        ifstream file("temp_package.xml");
        if (!file.is_open()) {
            cout << "X Cannot read downloaded file" << endl;
            cout << "-> Using test data for demonstration" << endl;
            return getTestDependencies(currentPackage, currentVersion);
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
            return getTestDependencies(currentPackage, currentVersion);

        }
        
        // Получили валидный XML, парсим реальные данные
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
        
        // Ищем все теги <dependency в XML
        size_t pos = 0;
        while ((pos = xmlContent.find("<dependency", pos)) != string::npos) {
            size_t idStart = xmlContent.find("id=\"", pos);
            if (idStart == string::npos) {
                pos++;
                continue;
            }
            idStart += 4;
            
            size_t idEnd = xmlContent.find("\"", idStart);
            if (idEnd == string::npos) {
                pos++;
                continue;
            }
            
            string packageId = xmlContent.substr(idStart, idEnd - idStart);
            
            string packageVersion = "any"; 
            size_t versionStart = xmlContent.find("version=\"", idEnd);
            if (versionStart != string::npos) {
                versionStart += 9;
                size_t versionEnd = xmlContent.find("\"", versionStart);
                if (versionEnd != string::npos) {
                    packageVersion = xmlContent.substr(versionStart, versionEnd - versionStart);
                }
            }
            
            uniqueDeps[packageId] = packageVersion;
            pos = idEnd;
        }

        vector<pair<string, string>> dependencies;
        for (const auto& dep : uniqueDeps) {
            dependencies.push_back({dep.first, dep.second});
        }
        
        return dependencies;
    }
};

// Структура для узла графа с детьми
struct GraphNode {
    PackageInfo package;
    vector<GraphNode*> children;
    
    GraphNode(const PackageInfo& pkg) : package(pkg) {}
};

// Класс для построения графа зависимостей
class DependencyGraph {
private:
    NuGetDependencyFetcher& fetcher;
    string filter;
    int maxDepth;
    
    // Множество для отслеживания посещенных пакетов (для циклов)
    set<string> visitedPackages;
    
    // Рекурсивное построение подграфа для пакета
    GraphNode* buildSubgraph(const string& packageName, const string& version, int depth) {
        // Проверяем максимальную глубину
        if (depth > maxDepth) {
            return nullptr;
        }
        
        string packageKey = packageName + "@" + version;
        
        // Проверяем циклические зависимости
        if (visitedPackages.find(packageKey) != visitedPackages.end()) {
            cout << "  [CYCLE DETECTED] " << packageName << " v" << version << endl;
            return nullptr;
        }
        
        // Добавляем пакет в посещенные
        visitedPackages.insert(packageKey);
        
        // Создаем узел для текущего пакета
        GraphNode* node = new GraphNode(PackageInfo(packageName, version, depth));
        
        // Получаем зависимости текущего пакета
        vector<pair<string, string>> dependencies = fetcher.getDirectDependencies(packageName, version);
        
        // Обрабатываем каждую зависимость
        for (const auto& dep : dependencies) {
            // Проверяем фильтр - пропускаем пакеты, содержащие подстроку фильтра
            if (!filter.empty() && dep.first.find(filter) != string::npos) {
                cout << "  [FILTERED] " << dep.first << " (contains '" << filter << "')" << endl;
                continue;
            }
            
            // Рекурсивно строим подграф для зависимости
            GraphNode* child = buildSubgraph(dep.first, dep.second, depth + 1);
            if (child != nullptr) {
                node->children.push_back(child);
            }
        }
        
        return node;
    }
    
    // Рекурсивный сбор всех узлов графа в вектор
    void collectAllNodes(GraphNode* node, vector<PackageInfo>& result) {
        if (node == nullptr) return;
        
        // Добавляем текущий узел
        result.push_back(node->package);
        
        // Рекурсивно добавляем детей
        for (GraphNode* child : node->children) {
            collectAllNodes(child, result);
        }
    }
    
    // Рекурсивное удаление графа (очистка памяти)
    void deleteGraph(GraphNode* node) {
        if (node == nullptr) return;
        
        // Рекурсивно удаляем детей
        for (GraphNode* child : node->children) {
            deleteGraph(child);
        }
        
        // Удаляем текущий узел
        delete node;
    }

public:
    DependencyGraph(NuGetDependencyFetcher& f, const string& flt, int depth) 
        : fetcher(f), filter(flt), maxDepth(depth) {}
    
    // Построение графа зависимостей
    vector<PackageInfo> buildDependencyGraph(const string& startPackage, const string& startVersion) {
        visitedPackages.clear();
        
        // Строим граф рекурсивно
        GraphNode* root = buildSubgraph(startPackage, startVersion, 0);
        
        // Собираем все узлы в вектор
        vector<PackageInfo> result;
        collectAllNodes(root, result);
        
        // Очищаем память
        deleteGraph(root);
        
        return result;
    }
    
    // Публичный метод для построения дерева для визуализации
    GraphNode* buildTreeForVisualization(const string& startPackage, const string& startVersion) {
        visitedPackages.clear();
        return buildSubgraph(startPackage, startVersion, 0);
    }
    
    // Публичный метод для визуализации дерева
    void visualizeTree(GraphNode* node, int indent = 0) {
        if (node == nullptr) return;
        
        // Отступы для визуализации иерархии
        for (int i = 0; i < indent; i++) {
            cout << "  ";
        }
        
        // Простые символы вместо Unicode для надежности
        if (indent > 0) {
            cout << "-> ";
        }
        
        // Вывод информации о пакете
        cout << node->package.name << " v" << node->package.version;
        
        // Помечаем корневой пакет
        if (node->package.depth == 0) {
            cout << " [ROOT]";
        }
        
        cout << endl;
        
        // Рекурсивно визуализируем детей
        for (GraphNode* child : node->children) {
            visualizeTree(child, indent + 1);
        }
    }
        
    // Публичный метод для очистки памяти
    void cleanupTree(GraphNode* node) {
        deleteGraph(node);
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
        return true;
        
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return false;
    }
}

// Визуализация графа зависимостей
void visualizeDependencyGraph(const vector<PackageInfo>& graph, const string& rootPackage) {
    cout << "\n=== Dependency Graph for " << rootPackage << " ===" << endl;
    cout << "Total packages in graph: " << graph.size() << endl;
    cout << "\nGraph structure:" << endl;
    
    for (const auto& pkg : graph) {
        for (int i = 0; i < pkg.depth; i++) {
            cout << "  ";
        }
        
        if (pkg.depth > 0) {
            cout << "- ";
        }
        
        cout << pkg.name << " v" << pkg.version;
        cout << " (depth: " << pkg.depth << ")";
        
        if (pkg.depth == 0) {
            cout << " [ROOT]";
        }
        
        cout << endl;
    }
    
    cout << endl;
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
    // Установка кодировки консоли для правильного отображения русских символов
    system("chcp 65001 > nul");

    ConfigParser parser;

    // Считываем имя файла у пользователя
    string filename;
    cout << "Enter configuration file name (e.g., ../examples/config.ini): ";
    getline(cin, filename);
    if (filename.empty()) {
        filename = "../examples/config.ini";
    }

    try {
        // Загружаем настройки из config.ini
        parser.loadConfig(filename);
        
        // Проверяем параметры
        bool allValid = demonstrateErrorHandling(parser);
        
        // Если есть ошибки - останавливаем программу
        if (!allValid) {
            throw runtime_error("Configuration contains errors. Fix config file and try again.");
        }
        
        // Получаем параметры
        string packageName = parser.getString("package_name");
        string version = parser.getString("version");
        string repositoryUrl = parser.getString("repository_url");
        bool testMode = parser.getBool("test_mode");
        int maxDepth = parser.getInt("max_depth");
        string filter = parser.getString("filter");
        
        // Создаем сборщик зависимостей и граф
        NuGetDependencyFetcher fetcher(packageName, version, repositoryUrl, testMode);
        DependencyGraph graphBuilder(fetcher, filter, maxDepth);
        
        cout << "\n=== Building Dependency Graph ===" << endl;
        cout << "Starting BFS traversal from: " << packageName << " v" << version << endl;
        cout << "Max depth: " << maxDepth << endl;
        if (!filter.empty()) {
            cout << "Filter: skipping packages containing '" << filter << "'" << endl;
        }
        cout << endl;

        // Строим граф зависимостей и получаем вектор всех пакетов
        vector<PackageInfo> dependencyGraph = graphBuilder.buildDependencyGraph(packageName, version);

        // Строим дерево для правильной визуализации
        GraphNode* root = graphBuilder.buildTreeForVisualization(packageName, version);

        cout << "\n=== Dependency Graph for " << packageName << " ===" << endl;
        cout << "Total packages in graph: " << dependencyGraph.size() << endl;
        cout << "\nGraph structure:" << endl;
        cout << "================\n" << endl;

        // Визуализируем результат в виде правильного дерева
        graphBuilder.visualizeTree(root);

        cout << "\n================\n" << endl;

        // Очищаем память, выделенную для графа
        graphBuilder.cleanupTree(root);
        
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        system("pause");
        return 1;
    }
    
    system("pause");
    return 0;
}