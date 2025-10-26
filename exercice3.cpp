#include <iostream>
#include <vector>
#include <memory>
#include <string>
class Plugin {
public:
    virtual std::string nom() const = 0;
    virtual std::string traiter(const std::string& texte) = 0;
    virtual ~Plugin() {}

    static std::unique_ptr<Plugin> creerPlugin(const std::string& type);
};
class CorrecteurOrthographique : public Plugin {
public:
    std::string nom() const override {
        return "Correcteur Orthographique";
    }

    std::string traiter(const std::string& texte) override {
        std::string res = texte;
        size_t pos = res.find("bjr");
        if (pos != std::string::npos)
            res.replace(pos, 3, "bonjour");
        return res;
    }
};
class TraducteurAnglais : public Plugin {
public:
    std::string nom() const override {
        return "Traducteur Anglais";
    }

    std::string traiter(const std::string& texte) override {
        std::string res = texte;
        size_t pos = res.find("bonjour");
        if (pos != std::string::npos)
            res.replace(pos, 7, "hello");
        return res;
    }
};
class AnalyseurStyle : public Plugin {
public:
    std::string nom() const override {
        return "Analyseur de Style";
    }

    std::string traiter(const std::string& texte) override {
        std::string res = texte;
        if (res.size() > 30)
            res += " le texte est long";
        return res;
    }
};
std::unique_ptr<Plugin> Plugin::creerPlugin(const std::string& type) {
    if (type == "correcteur") return std::make_unique<CorrecteurOrthographique>();
    if (type == "traducteur") return std::make_unique<TraducteurAnglais>();
    if (type == "style") return std::make_unique<AnalyseurStyle>();
    return nullptr;
}
int main() {
    std::vector<std::unique_ptr<Plugin>> plugins;
    plugins.push_back(Plugin::creerPlugin("correcteur"));
    plugins.push_back(Plugin::creerPlugin("traducteur"));
    plugins.push_back(Plugin::creerPlugin("style"));
    std::string texte;
    std::cout << "Entrez un texte : ";
    std::getline(std::cin, texte);
    for (const auto& p : plugins) {
        texte = p->traiter(texte);
        std::cout << "\nPlugin : " << p->nom() << "\n";
        std::cout << texte << "\n";
    }

    return 0;
}
