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

    // Проверить наличие параметра
    bool hasParameter(const string& key) const {
        return config.find(key) != config.end();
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
        
        cout << "Downloading from NuGet..." << endl;
        cout << "URL: " << nuspecUrl << endl;
        
        // Скачиваем файл через curl
        string command = "curl -s \"" + nuspecUrl + "\" > temp_package.xml 2>nul";
        int result = system(command.c_str());
        
        // Если curl не сработал - используем тестовые данные
        if (result != 0) {
            cout << "Network error - using test data" << endl;
            return getTestDependencies(currentPackage, currentVersion);
        }
        
        // Читаем скачанный файл
        ifstream file("temp_package.xml");
        if (!file.is_open()) {
            cout << "Cannot read downloaded file - using test data" << endl;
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
            cout << "NuGet API error - using test data" << endl;
            return getTestDependencies(currentPackage, currentVersion);
        }
        
        // Получили валидный XML, парсим реальные данные
        dependencies = parseDependenciesFromXml(xmlContent);
        system("del temp_package.xml 2>nul");
        
        if (dependencies.empty()) {
            cout << "Download successful - no dependencies" << endl;
        } else {
            cout << "Download successful - " << dependencies.size() << " dependencies" << endl;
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

// Структура для порядка загрузки
struct LoadOrderInfo {
    string packageName;
    string version;
    int loadOrder;
    
    LoadOrderInfo(const string& n, const string& v, int order) 
        : packageName(n), version(v), loadOrder(order) {}
};

// Класс для построения графа зависимостей
class DependencyGraph {
private:
    NuGetDependencyFetcher& fetcher;
    string filter;
    int maxDepth;
    bool testMode;
    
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
            cout << "  [CYCLE] " << packageName << " v" << version << endl;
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

    // Вспомогательный рекурсивный метод для DFS обхода
    void dfsTraversal(const string& pkgName, const string& pkgVersion, int depth,
                     set<string>& visited, vector<LoadOrderInfo>& loadOrder) {
        // Проверяем максимальную глубину
        if (depth > maxDepth) return;
        
        // Проверяем, не посещали ли уже этот пакет
        string packageKey = pkgName + "@" + pkgVersion;
        if (visited.find(packageKey) != visited.end()) {
            return;
        }
        
        // Помечаем пакет как посещённый
        visited.insert(packageKey);
        
        // Получаем зависимости текущего пакета
        vector<pair<string, string>> dependencies = fetcher.getDirectDependencies(pkgName, pkgVersion);
        
        // Рекурсивно обрабатываем все зависимости
        for (const auto& dep : dependencies) {
            // Пропускаем пакеты, которые содержат подстроку фильтра
            if (!filter.empty() && dep.first.find(filter) != string::npos) {
                continue;
            }
            // Рекурсивный вызов для зависимости
            dfsTraversal(dep.first, dep.second, depth + 1, visited, loadOrder);
        }
        
        // После обработки всех зависимостей добавляем текущий пакет
        loadOrder.push_back(LoadOrderInfo(pkgName, pkgVersion, 0));
    }

public:
    DependencyGraph(NuGetDependencyFetcher& f, const string& flt, int depth, bool test) 
        : fetcher(f), filter(flt), maxDepth(depth), testMode(test) {}
    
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
        
        for (int i = 0; i < indent; i++) {
            cout << "  ";
        }
        
        if (indent > 0) {
            cout << "-> ";
        }
        
        cout << node->package.name << " v" << node->package.version;
        
        if (node->package.depth == 0) {
            cout << " [ROOT]";
        }
        
        cout << endl;
        
        for (GraphNode* child : node->children) {
            visualizeTree(child, indent + 1);
        }
    }
        
    // Публичный метод для очистки памяти
    void cleanupTree(GraphNode* node) {
        deleteGraph(node);
    }

    // Построение порядка загрузки зависимостей (топологическая сортировка)
    vector<LoadOrderInfo> buildLoadOrder(const string& startPackage, const string& startVersion) {
        set<string> visited;
        vector<LoadOrderInfo> loadOrder;
        
        // Запускаем DFS обход из корневого пакета
        dfsTraversal(startPackage, startVersion, 0, visited, loadOrder);
        
        // Присваиваем правильные номера загрузки
        for (size_t i = 0; i < loadOrder.size(); ++i) {
            loadOrder[i].loadOrder = i + 1;
        }
        
        return loadOrder;
    }

    // Сравнение с реальным менеджером пакетов
    void compareWithRealManager(const vector<LoadOrderInfo>& ourOrder, const string& packageName, const string& version) {
        cout << "\n=== Comparison with Real Package Manager ===" << endl;

        // Объясняем различия
        cout << "\nReal package manager differences:" << endl;
        cout << "+ Version conflict resolution" << endl;
        cout << "+ Parallel download optimization" << endl;
        cout << "+ Cached packages handling" << endl;
        cout << "+ Semantic versioning rules" << endl;
        
        // Для тестового режима показываем пример
        if (testMode && packageName == "A") {
            cout << "\nExample real manager order for package A:" << endl;
            cout << "1. B v1.0 and C v1.0 (parallel)" << endl;
            cout << "2. D v1.0, E v1.0, F v1.0 (parallel)" << endl;
            cout << "3. G v1.0, H v1.0 (parallel)" << endl;
            cout << "4. I v1.0" << endl;
            cout << "5. J v1.0" << endl;
            cout << "6. A v1.0 (after all dependencies)" << endl;
        }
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
        DependencyGraph graphBuilder(fetcher, filter, maxDepth, testMode);
        
        cout << "\n=== Building Dependency Graph ===" << endl;
        cout << "Starting from: " << packageName << " v" << version << endl;
        cout << "Max depth: " << maxDepth << endl;
        if (!filter.empty()) {
            cout << "Filter: '" << filter << "'" << endl;
        }
        cout << endl;

        // Строим граф зависимостей
        vector<PackageInfo> dependencyGraph = graphBuilder.buildDependencyGraph(packageName, version);

        // Строим дерево для визуализации
        GraphNode* root = graphBuilder.buildTreeForVisualization(packageName, version);

        cout << "\n=== Dependency Graph for " << packageName << " ===" << endl;
        cout << "Total packages: " << dependencyGraph.size() << endl;
        cout << "\nGraph structure:" << endl;
        cout << "================\n" << endl;

        // Визуализируем результат в виде дерева
        graphBuilder.visualizeTree(root);

        cout << "\n================\n";

        // Очищаем память
        graphBuilder.cleanupTree(root);

        // Проверяем, нужно ли выводить порядок загрузки
        bool showLoadOrder = parser.hasParameter("show_load_order") && parser.getBool("show_load_order");

        if (showLoadOrder) {
            cout << "\n=== Dependency Load Order ===" << endl;
            
            // Строим порядок загрузки
            vector<LoadOrderInfo> loadOrder = graphBuilder.buildLoadOrder(packageName, version);
            
            // Выводим порядок загрузки
            cout << "Load order sequence:" << endl;
            for (const auto& pkg : loadOrder) {
                cout << pkg.loadOrder << ". " << pkg.packageName << " v" << pkg.version << endl;
            }
            
            // Сравниваем с реальным менеджером
            graphBuilder.compareWithRealManager(loadOrder, packageName, version);
        }
        cout << endl;
        
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        system("pause");
        return 1;
    }
    
    system("pause");
    return 0;
}