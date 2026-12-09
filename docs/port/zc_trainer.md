# Treino de Z-Counter

Um mod de treino para o Z-Counter (Cima + Quadrado). Fica na janela do F1, aba **Treino**.

## Como o jogo decide o counter

- `src/battle/btl_input.c`, condição de input 38: Cima e Quadrado recém-apertados **no mesmo frame**.
- `src/battle/btl_char_move.c`, `BtlMove_UpdateDefenseTimers`: a janela do lutador (+0x1070) fica em -30; o
  aperto a põe em 1. Ela desce um por frame. Apertar de novo antes de ela voltar a -30 a põe em -1: uma trava de
  cerca de 30 frames.
- `src/battle/btl_char_hit.c`, `BtlHit_CheckGuard`: o counter (resultado de guarda 8) sai quando é o **primeiro
  hit** do golpe do atacante, a animação do defensor tem a flag 0x31 e a janela está acima de 0.
- Os timers rodam antes da colisão no mesmo frame, então a janela só vale no frame do próprio aperto: **1 frame**
  (1/30 s), o frame em que o primeiro hit é testado.

## O que o mod faz

- **Avisador** (painel embaixo, no meio da luta): o resultado de cada tentativa (PERFEITO, X frames cedo, X frames
  tarde, travado, ou "na hora, mas sem counter aqui" quando a sua animação naquele momento não tem a flag 0x31),
  uma régua de -8 a +8 frames, uma luz que pisca no frame exato do primeiro hit de cada golpe (verde quando o
  counter era possível), a barra da trava e os números da sessão. Só lê o jogo, então também aparece no online
  (para quem joga, não para quem assiste).
- **Auto Z-Counter**: abre a janela do counter no frame exato do primeiro hit do adversário, sem precisar apertar
  Cima + Quadrado. Conta como `auto N` nos números da sessão. Offline abre a janela direto; online corrige o pad
  que este lado já enviou e refaz o frame com rollback, para o outro jogador ver o mesmo counter (sem rollback na
  conexão, o auto não atua online). Só a contagem do painel ignora os frames refeitos.
- **Auto Teleport / defesa**: com **R2 + R1 segurados**, no frame exato em que **qualquer golpe** encosta o lutador
  se defende sozinho. A guarda no instante do golpe abre a janela de defesa (`chr->unk107C`,
  `BtlMove_UpdateDefenseTimers`): em `BtlHit_CheckRush` o contato de rush/agarre vira esquiva — o atacante leva a
  flag 0x63 (erro) e o defensor 0x74/0x75, que viram o passo vazio (afterimage) no frame seguinte, com
  invulnerabilidade (flags 0x42..0x46); nos golpes comuns e ki blasts o Circle vira a guarda daquele frame. Offline o
  mod marca a esquiva direto e ela vale contra tudo; online ele corrige o pad do frame com **Circle apertado** e o
  rollback refaz o frame nos dois lados (esquiva rushes/agarres e guarda golpes/blasts, que é o máximo que o jogo
  aceita só com pad). Sem rollback, não atua online. Para **ki blasts** (ex.: Destructo Disc) o pad online leva
  **Circle + direção**: o jogo lê "guarda + lado" e abre a janela de aparo (`chr->unk1074`), que o
  `BtlColl_TryDeflect` usa para **aparar** o golpe (não depende do lock-on da janela de guarda). No online a janela
  da guarda (`chr->unk107C`, `BtlMove_UpdateDefenseTimers`) só abre com **lock-on** (flag 5) e fica cerca de 34
  frames em recarga depois de cada aperto de guarda; por isso o Auto Teleport online só esquiva rushes/agarres quando
  você está travado no adversário e a janela está livre (o mod nem aperta Circle fora disso, para não gastar a
  recarga). A janela do Auto Z-Counter não exige lock-on, então ele tende a parecer mais confiável online. Conta como
  `tp N` nos números da sessão; com a opção ligada, o painel mostra também uma linha de estado da guarda
  (`guarda pronta`, `recarga da guarda`, `sem lock-on`, `ocupado`), para ver na hora por que um golpe passou. O mod
  ainda espera 35 blanks desde o último Circle que ele mesmo apertou: no último frame da recarga `unk107C` já marca
  -30, mas apertar ali o fecharia (-1) em vez de abrir. A opção `zc_teleport` (ligada por default) desliga o recurso.
- **Boneco de treino**: troca os botões da IA do lado da CPU por um roteiro: golpe único em ritmo fixo, rush combo
  em loop, golpe único com intervalo aleatório, parado, ou só defende. Longe do adversário ele vai até você (dash).
- **Vida e ki infinitos** enquanto o boneco está ligado.

O boneco e a vida infinita escrevem no estado da luta: ficam desligados no online. O auto offline também escreve na
janela de defesa (e nas flags da esquiva); online ele entra como input enviado aos dois lados (pad corrigido e
rollback), por isso não causa desync.

## Onde está

| Arquivo | O quê |
|---|---|
| `port/src/zc_train.c` | a lógica: compara os frames, guarda o resultado, o roteiro do boneco, as opções |
| `port/src/gs/zc_train.h` | o que o painel lê |
| `port/src/gs/zc_train_ui.cpp` | o painel e a aba Treino |
| `src/battle/btl_char_move.c`, `btl_char_hit.c`, `btl_char_mgr.c` | ganchos `#ifdef PORT`: contagem dos frames, abertura da janela pelo auto e o Auto Teleport / defesa no contato do rush e no teste de golpe (`BtlHit_CheckRush`, `BtlHit_TestHit`) |
| `src/battle/btl_char_coll_b.c` | gancho `#ifdef PORT`: o Auto Teleport / defesa no volume de acerto do super e dos blasts (`BtlColl_TryDodge`) |
| `port/src/gs/net.c` | o auto online: corrige o pad do blank e refaz o frame com rollback (Z-Counter e Teleport) |
| `src/battle/btl_ai_mgr.c` | gancho `#ifdef PORT`: os botões do boneco e a reposição de vida e ki |

Opções gravadas: `zc_auto`, `zc_teleport`, `zc_overlay`, `zc_dummy`, `zc_period`, `zc_refill`.

## Versão sempre atualizada

`.github/workflows/treino.yml` roda todo dia: se o projeto oficial (z3xox/Tenkaichi3Decomp) tem coisa nova, junta
com o mod, compila o zip do Windows e o publica como release. O download mais recente fica em
`https://github.com/danruimdegame/Tenkaichi3Decomp/releases/latest`, sem precisar de conta no GitHub.
