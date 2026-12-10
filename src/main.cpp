// Compilar:
// g++ -O2 -o main main.cpp

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "ABB_Recursiva.cpp"
#include "ABB_Iterativa.cpp"

void destruirArvore(No* raiz) {
    if (raiz == nullptr) {
        return;
    }
    destruirArvore(raiz->esquerdo);
    destruirArvore(raiz->direito);
    delete raiz;
}

namespace fs = std::filesystem;
using Relogio = std::chrono::steady_clock;

struct ResultadoExperimento {
    int n = 0;
    std::string metodo;
    long long comparacoesConstrucao = 0;
    long long comparacoesConsulta = 0;
    double tempoConstrucaoMs = 0.0;
    double tempoConsultaMs = 0.0;
    int encontrados = 0;
};

std::vector<int> lerChaves(const fs::path& caminho) {
    std::ifstream arquivo(caminho);
    if (!arquivo) {
        throw std::runtime_error("Nao foi possivel abrir: " + caminho.string());
    }

    std::vector<int> chaves;
    std::string token;
    while (arquivo >> token) {
        // Ignora lixo
        try {
            size_t pos = 0;
            const int valor = std::stoi(token, &pos);
            if (pos > 0) {
                chaves.push_back(valor);
            }
        } catch (const std::exception&) { }
    }
    return chaves;
}

bool temPastaEntradas(const fs::path& dir) {
    if (!fs::exists(dir) || !fs::is_directory(dir)) {
        return false;
    }
    for (const auto& entrada : fs::directory_iterator(dir)) {
        if (!entrada.is_directory()) {
            continue;
        }
        const std::string nome = entrada.path().filename().string();
        if (nome.rfind("Entradas", 0) == 0) {
            return true;
        }
    }
    return false;
}

fs::path encontrarPastaEntradas(const fs::path& raiz) {
    for (const auto& entrada : fs::directory_iterator(raiz)) {
        if (!entrada.is_directory()) {
            continue;
        }
        const std::string nome = entrada.path().filename().string();
        if (nome.rfind("Entradas", 0) == 0) {
            return entrada.path();
        }
    }
    throw std::runtime_error("Pasta de entradas nao encontrada.");
}

fs::path resolverRaizProjeto(int argc, char* argv[]) {
    if (argc >= 2) {
        return fs::path(argv[1]);
    }

    const fs::path cwd = fs::current_path();
    if (temPastaEntradas(cwd)) {
        return cwd;
    }

    const fs::path pai = cwd.parent_path();
    if (cwd.filename() == "src" && temPastaEntradas(pai)) {
        return pai;
    }

    return cwd;
}

ResultadoExperimento executarRecursivo(const std::vector<int>& construir, const std::vector<int>& consultar) {
    ResultadoExperimento r;
    r.n = static_cast<int>(construir.size());
    r.metodo = "recursiva";

    No* raiz = nullptr;
    long long comps = 0;

    auto inicio = Relogio::now();
    for (int chave : construir) {
        raiz = inserirRecursivo(raiz, chave, comps);
    }
    auto fim = Relogio::now();

    r.comparacoesConstrucao = comps;
    r.tempoConstrucaoMs = std::chrono::duration<double, std::milli>(fim - inicio).count();

    comps = 0;
    int achados = 0;
    inicio = Relogio::now();
    for (int chave : consultar) {
        if (buscarRecursivo(raiz, chave, comps)) {
            achados++;
        }
    }
    fim = Relogio::now();

    r.comparacoesConsulta = comps;
    r.tempoConsultaMs = std::chrono::duration<double, std::milli>(fim - inicio).count();
    r.encontrados = achados;

    destruirArvore(raiz);
    return r;
}

ResultadoExperimento executarIterativo(const std::vector<int>& construir, const std::vector<int>& consultar) {
    ResultadoExperimento r;
    r.n = static_cast<int>(construir.size());
    r.metodo = "iterativa";

    No* raiz = nullptr;
    long long comps = 0;

    auto inicio = Relogio::now();
    for (int chave : construir) {
        raiz = inserirIterativo(raiz, chave, comps);
    }
    auto fim = Relogio::now();

    r.comparacoesConstrucao = comps;
    r.tempoConstrucaoMs = std::chrono::duration<double, std::milli>(fim - inicio).count();

    comps = 0;
    int achados = 0;
    inicio = Relogio::now();
    for (int chave : consultar) {
        if (buscarIterativo(raiz, chave, comps)) {
            achados++;
        }
    }
    fim = Relogio::now();

    r.comparacoesConsulta = comps;
    r.tempoConsultaMs =
        std::chrono::duration<double, std::milli>(fim - inicio).count();
    r.encontrados = achados;

    destruirArvore(raiz);
    return r;
}

void escreverCabecalho(std::ostream& out) {
    out << "n;metodo;comparacoes_construcao;tempo_construcao_ms;"
           "comparacoes_consulta;tempo_consulta_ms;encontrados\n";
}

void escreverResultado(std::ostream& out, const ResultadoExperimento& r) {
    out << r.n << ';'
        << r.metodo << ';'
        << r.comparacoesConstrucao << ';'
        << std::fixed << std::setprecision(4) << r.tempoConstrucaoMs << ';'
        << r.comparacoesConsulta << ';'
        << std::fixed << std::setprecision(4) << r.tempoConsultaMs << ';'
        << r.encontrados << '\n';
}

void imprimirResumo(const ResultadoExperimento& r) {
    std::cout << "  [" << r.metodo << "] "
              << "construcao: " << r.comparacoesConstrucao << " comps, "
              << std::fixed << std::setprecision(3) << r.tempoConstrucaoMs << " ms | "
              << "consulta: " << r.comparacoesConsulta << " comps, "
              << r.tempoConsultaMs << " ms | "
              << "encontrados: " << r.encontrados << '/' << r.n << '\n';
}

template <typename FuncaoExecutar> ResultadoExperimento mediaCincoExecucoes(FuncaoExecutar executar,
                                         const std::vector<int>& construir,
                                         const std::vector<int>& consultar) {
    double somaConstrucao = 0.0;
    double somaConsulta = 0.0;
    ResultadoExperimento ultimo;

    for (int execucao = 0; execucao < 6; execucao++) {
        ResultadoExperimento r = executar(construir, consultar);
        if (execucao > 0) {
            somaConstrucao += r.tempoConstrucaoMs;
            somaConsulta += r.tempoConsultaMs;
            ultimo = r;
        }
    }

    ultimo.tempoConstrucaoMs = somaConstrucao / 5.0;
    ultimo.tempoConsultaMs = somaConsulta / 5.0;
    return ultimo;
}

int main(int argc, char* argv[]) {
    try {
        const fs::path raiz = resolverRaizProjeto(argc, argv);
        const fs::path pastaEntradas = encontrarPastaEntradas(raiz);
        const fs::path pastaConstruir = pastaEntradas / "Construir";
        const fs::path pastaConsultar = pastaEntradas / "Consultar";
        const fs::path pastaSaidas = raiz / "Saidas";

        fs::create_directories(pastaSaidas);

        std::vector<fs::path> arquivos;
        for (const auto& entrada : fs::directory_iterator(pastaConstruir)) {
            if (entrada.path().extension() == ".txt") {
                arquivos.push_back(entrada.path());
            }
        }
        std::sort(arquivos.begin(), arquivos.end(),
                  [](const fs::path& a, const fs::path& b) {
                      return std::stoi(a.stem().string()) < std::stoi(b.stem().string());
                  });

        const fs::path csvGeral = pastaSaidas / "resultados.csv";
        std::ofstream saidaGeral(csvGeral);
        escreverCabecalho(saidaGeral);

        std::cout << "Entradas: " << pastaEntradas << '\n';
        std::cout << "Saidas:   " << pastaSaidas << '\n';
        std::cout << "Arquivos: " << arquivos.size() << "\n\n";

        for (const fs::path& arqConstruir : arquivos) {
            const std::string nome = arqConstruir.filename().string();
            const fs::path arqConsultar = pastaConsultar / nome;

            if (!fs::exists(arqConsultar)) {
                std::cerr << "Aviso: sem arquivo de consulta para " << nome << '\n';
                continue;
            }

            std::cout << "Processando " << nome << "...\n";

            const std::vector<int> chavesConstruir = lerChaves(arqConstruir);
            const std::vector<int> chavesConsultar = lerChaves(arqConsultar);

            const ResultadoExperimento rec = mediaCincoExecucoes(
                executarRecursivo, chavesConstruir, chavesConsultar);
            const ResultadoExperimento it = mediaCincoExecucoes(
                executarIterativo, chavesConstruir, chavesConsultar);

            imprimirResumo(rec);
            imprimirResumo(it);

            escreverResultado(saidaGeral, rec);
            escreverResultado(saidaGeral, it);

            const fs::path csvIndividual = pastaSaidas / ("resultado_" + arqConstruir.stem().string() + ".csv");
            std::ofstream saidaInd(csvIndividual);
            escreverCabecalho(saidaInd);
            escreverResultado(saidaInd, rec);
            escreverResultado(saidaInd, it);
        }

        std::cout << "\nResultados salvos em: " << csvGeral << '\n';
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "Erro: " << ex.what() << '\n';
        return 1;
    }
}
