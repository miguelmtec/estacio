
# Super Trunfo em C — Nível Mestre 🃏

Implementando **Comparações Avançadas com Atributos Múltiplos** (Projeto final).  
Este repositório atende os requisitos funcionais e não funcionais do desafio.

## ✅ Funcionalidades
- Escolha **de dois atributos distintos** via **menus dinâmicos** (com `switch` + `default`).
- **Comparação por atributo** (maior vence; **exceção: Densidade → menor vence**).
- **Soma dos atributos** escolhidos e definição do vencedor (com operador **ternário**).
- **Tratamento de empate**.
- **Mensagens claras** com nomes dos países, atributos e valores.
- **Validação de entrada**: impede repetir o 1º atributo, trata opções inválidas.

## 🔧 Compilação e Execução

Com GCC:
```bash
gcc super_trunfo_mestre.c -o super_trunfo
./super_trunfo
```

No Windows (PowerShell ou CMD):
```bat
gcc super_trunfo_mestre.c -o super_trunfo.exe
super_trunfo.exe
```

## 🎮 Atributos Disponíveis
1. População  
2. Área (km²)  
3. PIB (bilhões de US$)  
4. Pontos Turísticos  
5. Densidade Demográfica (**menor vence**)  
6. PIB per Capita (US$)

## 🧪 Exemplo de Uso (saída resumida)
```
=== SUPER TRUNFO — Nivel Mestre (Comparacao com 2 atributos) ===
Carta 1: Brasil
Carta 2: Argentina

=== Escolha um atributo ===
1 - Populacao
2 - Area
3 - PIB
4 - Pontos Turisticos
5 - Densidade Demografica (menor vence)
6 - PIB per Capita
Opcao: 3

=== Escolha um atributo ===
1 - Populacao
2 - Area
4 - Pontos Turisticos
5 - Densidade Demografica (menor vence)
6 - PIB per Capita
Opcao: 6

Comparando atributo: PIB
  Brasil            : 2140.000      Argentina         : 632.000
  Regra: MAIOR vence -> Carta 1 venceu neste atributo.

Comparando atributo: PIB per Capita
  Brasil            : 10543.000     Argentina         : 13831.000
  Regra: MAIOR vence -> Carta 2 venceu neste atributo.

=== SOMA DOS ATRIBUTOS ===
Brasil -> PIB + PIB per Capita = 2150.543
Argentina -> PIB + PIB per Capita = 645.831

=== RESULTADO FINAL ===
Vencedor pela soma dos atributos: Brasil

Resumo por atributo: Brasil 1 x 1 Argentina
```

## 🧱 Estrutura do Código
- `struct Carta` com atributos e campos derivados (*densidade* e *PIB per capita*).
- Funções utilitárias: `calcular_derivados`, `nomeAtributo`, `valorAtributo`, `compararAtributo`.
- Menus dinâmicos: `lerOpcao` (impede repetir o 1º atributo e trata inválidos).
- Decisão final com operador **ternário**.
- Comentários e nomes descritivos para **manutenibilidade**.

## 📌 Observações
- As cartas são **pré-cadastradas** (conforme simplificação do desafio). Edite os valores no início do `main` se desejar.
- O programa usa `double` para valores decimais e `unsigned long long` para população.

## 👤 Autor
Miguel Mendonça Cardoso
