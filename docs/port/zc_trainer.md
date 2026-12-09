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
  se defende sozinho. O mod corrige o pad daquele blank e o rollback refaz o frame nos dois lados. Ele escolhe entre as
  duas rotas de defesa do próprio jogo:

  1. **Circle**, quando a janela está pronta (`BtlChar_IsFree`, **lock-on** flag 5 e `chr->unk1068/106C/107C` no piso).
     O `BtlMove_UpdateDefenseTimers` abre no frame refeito `chr->unk1068` (esquiva do golpe comum em
     `BtlHit_CheckDodge`), `chr->unk106C` (esquiva livre de supers/blasts em `BtlColl_TryDodge`), `chr->unk1078`
     (quebra-agarre) e `chr->unk107C` (aparo de rush/agarre em `BtlHit_CheckRush`). Em `BtlHit_CheckRush` o contato do
     rush/agarre vira o passo vazio (afterimage, flags 0x74/0x75) no frame seguinte. É a rota que não olha de que lado
     vem o golpe.
  2. **Cima + Quadrado**, quando a janela do Circle não pode abrir. Isso é o normal no meio de uma string: o
     `BtlMove_UpdateDefenseTimers` zera o aperto de guarda quando falta a flag 5 (`if (!BtlChar_TestFlag(chr, 5))
     on = 0;`), e o `BtlChar_UpdateLockOn` tira a flag 5 assim que a flag 0x93 sobe — o que acontece em todo frame de
     reação a golpe (`unkFF8 > 0`). Nesse caso o mod aperta **Cima + Quadrado**, a mesma entrada do Auto Z-Counter: a
     janela `chr->unk1070` não passa por esse portão e o `BtlHit_CheckGuard` a troca pelo counter (guarda 8), que
     **teleporta** o defensor para trás do atacante. É o que faz o Auto Teleport ficar tão confiável quanto o Auto
     Z-Counter, inclusive no golpe forte e no começo de uma string de costas.

  Assim todo contato tem uma das duas defesas; o mod nunca deixa o frame passar. A esquiva com Circle, quando sai,
  reabre as janelas nos frames seguintes pela flag 0x12C. Offline o mod marca a esquiva direto (flags de
  invulnerabilidade 0x42..0x46 e a esquiva 0x74/0x75) e ela vale contra tudo. Online, sem rollback ele não atua (como o
  Auto Z-Counter). Para **ki blasts** (ex.: Destructo Disc) o pad online leva **Circle + direção**: o jogo lê "guarda +
  lado" e abre a janela de aparo (`chr->unk1074`), que não depende do lock-on, e o `BtlColl_TryDeflect` **apara** o
  golpe. Conta como `tp N` nos números da sessão; com a opção ligada, o painel mostra também uma linha de estado da
  janela do Circle (`guarda pronta`, `recarga da guarda`, `sem lock-on`, `ocupado`) — ela só decide a rota. A opção
  `zc_teleport` (ligada por default) desliga o recurso.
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
