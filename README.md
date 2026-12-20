# Snake Game

Jogo da cobrinha (Snake) feito em C, que roda direto no terminal. A cobra anda por um tabuleiro de 20x20 caracteres, come comida espalhada aleatoriamente e cresce a cada pedaço comido. O jogo termina quando ela bate na parede ou no próprio corpo.

```
####################
#                  #
#    +             #
#                  #
#    @    +        #
#                  #
#         +   +    #
####################
Pontos: 0
```

## Como jogar

O jogo é por turnos: a cada tecla digitada, a cobra anda uma casa e o tabuleiro é redesenhado.

| Tecla | Ação |
|-------|------|
| `w`   | move para cima |
| `s`   | move para baixo |
| `a`   | move para a esquerda |
| `d`   | move para a direita |
| qualquer outra | encerra o jogo |

Digite a tecla e aperte **Enter**. Dá para digitar várias teclas seguidas antes do Enter (por exemplo `ddds`): cada uma conta como um movimento.

### Legenda do tabuleiro

| Símbolo | Significado |
|---------|-------------|
| `@` | cabeça da cobra |
| `*` | corpo da cobra |
| `+` | comida |
| `#` | parede |

### Regras

- A cobra começa na posição (5, 5) com tamanho 1.
- Há 10 comidas em posições aleatórias, diferentes a cada partida.
- Comer uma comida aumenta a cobra em 1 pedaço e soma 1 ponto.
- O jogo acaba (Game Over) se a cabeça encostar na parede ou no corpo.
- A pontuação final é mostrada ao fim da partida.

## Como compilar e executar

O código usa `termios.h` e `unistd.h`, então roda em **Linux, macOS ou WSL** (no Windows, use o WSL). É preciso ter um compilador C, como o `gcc`.

```bash
git clone https://github.com/carlamcq/snake_game.git
cd snake_game
gcc main.c -o snake
./snake
```

## Estrutura do projeto

```
snake_game/
├── main.c      # código-fonte do jogo
├── snake       # binário já compilado (Linux x86-64)
└── snake.exe   # binário já compilado (Linux x86-64, apesar da extensão)
```

Os dois binários são executáveis de Linux (ELF), não de Windows. Se não estiver em Linux x86-64, compile você mesma a partir do `main.c`.

## Como o código funciona

O laço principal em `main()` repete, a cada turno:

1. `fill_board()`: monta o tabuleiro vazio com as paredes.
2. `draw_food()` e `draw_snake()`: desenham a comida e a cobra.
3. `print_board()`: imprime o tabuleiro e a pontuação.
4. `read_keyboard()`: lê a tecla e move a cobra.
5. `game_rules()`: verifica colisão com a parede, colisão com o próprio corpo e se a cobra comeu alguma comida.

Constantes ajustáveis no topo do arquivo:

| Constante | Valor | O que controla |
|-----------|-------|----------------|
| `columns` | 20 | largura do tabuleiro |
| `rows` | 20 | altura do tabuleiro |
| `foods` | 10 | quantidade de comidas |
| `max_length` | 256 | tamanho máximo da cobra |

## Limitações conhecidas

- Não há tempo real: a cobra só anda quando o jogador digita uma tecla.
- A comida é sorteada sem checar se cai na posição inicial da cobra ou em outra comida, então pode haver menos de 10 comidas visíveis.
- O jogo não tem tela de vitória: quando todas as comidas acabam, a cobra continua andando até bater.
- Não há bloqueio de movimento reverso: com a cobra maior que 2 pedaços, ir para a direção oposta faz a cabeça entrar no corpo e dá Game Over.

## Ideias para evoluir

- Movimento automático em tempo real (modo não canônico do terminal com `termios`).
- Gerar nova comida a cada vez que uma for comida.
- Placar com recorde salvo em arquivo.
- Tela de vitória e menu inicial.
