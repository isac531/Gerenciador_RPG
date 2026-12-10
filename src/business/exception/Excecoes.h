#pragma once

#include <stdexcept>
#include <string>

// ---------- Excecoes de login (LoginInvalidoException) ----------
class LoginInvalidoException : public std::runtime_error {
public:
    explicit LoginInvalidoException(const std::string& mensagem)
        : std::runtime_error(mensagem) {}
};

class LoginLongoException : public LoginInvalidoException {
public:
    LoginLongoException()
        : LoginInvalidoException("O login deve ter no maximo 12 caracteres.") {}
};

class LoginVazioException : public LoginInvalidoException {
public:
    LoginVazioException()
        : LoginInvalidoException("O login nao pode ser vazio.") {}
};

class LoginComNumeroException : public LoginInvalidoException {
public:
    LoginComNumeroException()
        : LoginInvalidoException("O login nao pode conter numeros.") {}
};

class LoginEmUsoException : public LoginInvalidoException {
public:
    LoginEmUsoException()
        : LoginInvalidoException("Login ja esta em uso.") {}
};

// Falha de autenticacao (RF07, NF-SEG-02): a mensagem nao diz se o erro
// foi no login ou na senha.
class CredenciaisInvalidasException : public std::runtime_error {
public:
    CredenciaisInvalidasException()
        : std::runtime_error("Login ou senha invalidos.") {}
};

// ---------- Excecoes de senha (SenhaInvalidaException) ----------
class SenhaInvalidaException : public std::runtime_error {
public:
    explicit SenhaInvalidaException(const std::string& mensagem)
        : std::runtime_error(mensagem) {}
};

class SenhaIgualUsuarioException : public SenhaInvalidaException {
public:
    SenhaIgualUsuarioException()
        : SenhaInvalidaException("A senha nao pode ser igual ao login.") {}
};

class SenhaCaracteresInsuficientesException : public SenhaInvalidaException {
public:
    SenhaCaracteresInsuficientesException()
        : SenhaInvalidaException("A senha deve conter ao menos 3 dos 4 tipos: maiusculas, minusculas, numeros e especiais.") {}
};

class SenhaTamanhoInvalidoException : public SenhaInvalidaException {
public:
    SenhaTamanhoInvalidoException()
        : SenhaInvalidaException("A senha deve ter entre 8 e 128 caracteres.") {}
};

// ---------- Excecoes de armazenamento ----------
// Equivalente a IOException do Java: qualquer falha de leitura, gravacao
// ou arquivo corrompido nos repositorios e relancada com este tipo.
class FalhaArmazenamentoException : public std::runtime_error {
public:
    explicit FalhaArmazenamentoException(const std::string& mensagem)
        : std::runtime_error(mensagem) {}
};

// ---------- Excecao de identificador (IdInvalidoException) ----------
// ID que nao corresponde a nenhum cadastro (ex.: dono ou personagem inexistente).
class IdInvalidoException : public std::runtime_error {
public:
    explicit IdInvalidoException(const std::string& mensagem)
        : std::runtime_error(mensagem) {}
};

// ---------- Excecoes da ficha do personagem (FichaInvalidaException) ----------
class FichaInvalidaException : public std::runtime_error {
public:
    explicit FichaInvalidaException(const std::string& mensagem)
        : std::runtime_error(mensagem) {}
};

class NomePersonagemInvalidoException : public FichaInvalidaException {
public:
    NomePersonagemInvalidoException()
        : FichaInvalidaException("O nome do personagem deve ter de 1 a 30 caracteres.") {}
};

class NivelInvalidoException : public FichaInvalidaException {
public:
    NivelInvalidoException()
        : FichaInvalidaException("O nivel deve estar entre 1 e 20.") {}
};

class PontosDeVidaInvalidosException : public FichaInvalidaException {
public:
    PontosDeVidaInvalidosException()
        : FichaInvalidaException("Os pontos de vida devem ser maiores que zero.") {}
};

class AtributoInvalidoException : public FichaInvalidaException {
public:
    explicit AtributoInvalidoException(const std::string& atributo)
        : FichaInvalidaException("O atributo " + atributo + " deve estar entre 1 e 30.") {}
};

// ---------- Excecao de permissao (PermissaoNegadaException) ----------
// O usuario existe, mas o papel dele (ou o fato de nao ser o mestre da
// campanha ou o dono do personagem) nao permite a operacao.
class PermissaoNegadaException : public std::runtime_error {
public:
    explicit PermissaoNegadaException(const std::string& mensagem)
        : std::runtime_error(mensagem) {}
};

// ---------- Excecoes dos dados da campanha (CampanhaInvalidaException) ----------
class CampanhaInvalidaException : public std::runtime_error {
public:
    explicit CampanhaInvalidaException(const std::string& mensagem)
        : std::runtime_error(mensagem) {}
};

class NomeCampanhaInvalidoException : public CampanhaInvalidaException {
public:
    NomeCampanhaInvalidoException()
        : CampanhaInvalidaException("O nome da campanha deve ter de 1 a 40 caracteres.") {}
};

class NomeCampanhaEmUsoException : public CampanhaInvalidaException {
public:
    NomeCampanhaEmUsoException()
        : CampanhaInvalidaException("O mestre ja tem uma campanha com esse nome.") {}
};

class DescricaoCampanhaInvalidaException : public CampanhaInvalidaException {
public:
    DescricaoCampanhaInvalidaException()
        : CampanhaInvalidaException("A descricao da campanha deve ter no maximo 200 caracteres.") {}
};

class LimiteJogadoresInvalidoException : public CampanhaInvalidaException {
public:
    LimiteJogadoresInvalidoException()
        : CampanhaInvalidaException("O limite de jogadores deve estar entre 1 e 12.") {}
};

class LimiteMenorQueParticipantesException : public CampanhaInvalidaException {
public:
    LimiteMenorQueParticipantesException()
        : CampanhaInvalidaException(
              "O limite de jogadores nao pode ser menor que o numero de jogadores na campanha.") {}
};

// ---------- Excecoes da entrada em campanha (ParticipacaoInvalidaException) ----------
class ParticipacaoInvalidaException : public std::runtime_error {
public:
    explicit ParticipacaoInvalidaException(const std::string& mensagem)
        : std::runtime_error(mensagem) {}
};

class CampanhaEncerradaException : public ParticipacaoInvalidaException {
public:
    CampanhaEncerradaException()
        : ParticipacaoInvalidaException("A campanha esta encerrada e nao aceita jogadores.") {}
};

class CampanhaCheiaException : public ParticipacaoInvalidaException {
public:
    CampanhaCheiaException()
        : ParticipacaoInvalidaException("A campanha ja atingiu o limite de jogadores.") {}
};

class JogadorJaParticipaException : public ParticipacaoInvalidaException {
public:
    JogadorJaParticipaException()
        : ParticipacaoInvalidaException("Este jogador ja participa da campanha.") {}
};

// ---------- Excecao de participacao ausente (SemParticipacaoAtivaException) ----------
// O usuario nao e o mestre da campanha e nao tem participacao ativa nela.
class SemParticipacaoAtivaException : public PermissaoNegadaException {
public:
    SemParticipacaoAtivaException()
        : PermissaoNegadaException(
              "Apenas o mestre da campanha ou um jogador com participacao ativa pode usar as rolagens dela.") {}
};

// ---------- Excecoes dos dados da rolagem (RolagemInvalidaException) ----------
class RolagemInvalidaException : public std::runtime_error {
public:
    explicit RolagemInvalidaException(const std::string& mensagem)
        : std::runtime_error(mensagem) {}
};

class ExpressaoRolagemInvalidaException : public RolagemInvalidaException {
public:
    ExpressaoRolagemInvalidaException()
        : RolagemInvalidaException("Expressao invalida. Use NdX+M, por exemplo 2d6+3.") {}
};

class QuantidadeDadosInvalidaException : public RolagemInvalidaException {
public:
    QuantidadeDadosInvalidaException()
        : RolagemInvalidaException("A quantidade de dados deve estar entre 1 e 20.") {}
};

class TipoDadoInvalidoException : public RolagemInvalidaException {
public:
    TipoDadoInvalidoException()
        : RolagemInvalidaException("O dado deve ser D4, D6, D8, D10, D12, D20 ou D100.") {}
};

class ModificadorRolagemInvalidoException : public RolagemInvalidaException {
public:
    ModificadorRolagemInvalidoException()
        : RolagemInvalidaException("O modificador deve estar entre -100 e +100.") {}
};

class MotivoRolagemInvalidoException : public RolagemInvalidaException {
public:
    MotivoRolagemInvalidoException()
        : RolagemInvalidaException("O motivo da rolagem deve ter no maximo 100 caracteres.") {}
};
