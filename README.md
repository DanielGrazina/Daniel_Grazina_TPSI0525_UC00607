# 🧾 Mini-Sistema RH — Calendário de Férias/Faltas

## 📘 Descrição Geral

O **Mini-Sistema RH** é uma aplicação em C++ (modo consola) que permite gerir colaboradores de uma empresa e registar as suas férias e faltas.

O objetivo é proporcionar um sistema simples de registo e consulta, com validação de datas, evitação de fins de semana, e armazenamento persistente com encriptação pedagógica dos nomes.

---

## ⚙️ Funcionalidades Principais

### Adicionar Colaborador
- Permite registar novos colaboradores, evitando nomes duplicados.

### Marcar/Desmarcar Férias e Faltas
- O utilizador escolhe um colaborador e indica a data.
- O programa valida se o dia existe e se não é fim de semana.
- Caso o dia já esteja marcado, a marcação é removida (toggle).

### Listar Colaboradores
- Mostra todos os colaboradores registados.

### Visualizar Calendário Mensal
Mostra os dias do mês com:
- **F** → Férias
- **X** → Falta
- **.** → Fins de semana
- **Espaço** → Dia normal

### Gravar e Carregar Dados
- Todos os dados são guardados num ficheiro `dados.txt` ao sair.
- Ao iniciar o programa, os dados são automaticamente carregados.

---

## 🧩 Estrutura do Programa

O projeto está dividido em três módulos principais:

### `colaborador.h/.cpp`
Define a estrutura `Colaborador` e funções auxiliares de data (validação, dias do mês, fim de semana).

### `io.h/.cpp`
Contém as funções de entrada/saída de dados (guardar, carregar, listar, marcar, visualizar calendário) e a implementação da cifra.

### `main.cpp`
Contém o menu principal e coordena as interações com o utilizador.

---

## 🔐 Cifra Pedagógica (Encriptação)

Para garantir uma simples privacidade dos nomes gravados em ficheiro, é usada uma **Cifra de César**, que consiste em deslocar cada caractere **+3 posições** na tabela ASCII.

**Exemplo:**
```
Texto original:  ANA
Texto cifrado:   DQD
```

No momento de leitura, o programa faz a operação inversa (−3 posições), recuperando o nome original.

💡 **Esta cifra é apenas pedagógica** — serve para demonstrar o conceito de encriptação, não sendo segura para uso real.

---

## 💾 Persistência dos Dados

Os dados são guardados no ficheiro `dados.txt` no formato:

```
(Nome cifrado);YYYY-MM-DD:F,YYYY-MM-DD:X,
```

**Exemplo:**
```
DQR;2025-07-15:F,2025-08-01:X,
```

Ao iniciar o programa, o ficheiro é lido, os nomes são decifrados e as marcações são reconstruídas na memória.

---

## 🧮 Validações Implementadas

- Mês e dia válidos (considera anos bissextos).
- Não permite marcar fins de semana.
- Impede colaboradores com o mesmo nome.
- Verificação automática de limites do calendário.

---

## 🖥️ Execução

### Compilar:
```bash
g++ main.cpp colaborador.cpp io.cpp -o mini_rh
```

### Executar:
```bash
./mini_rh
```