/* Treino de Z-Counter: o que port/src/zc_train.c guarda para o painel (gs/zc_train_ui.cpp) e as opções. */
#ifndef ZC_TRAIN_H
#define ZC_TRAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Resultado da última tentativa. */
enum {
    ZC_NONE = 0,
    ZC_PERFECT,  /* no frame certo: o counter saiu */
    ZC_EARLY,    /* diff frames antes do hit */
    ZC_LATE,     /* diff frames depois */
    ZC_MISSED,   /* o primeiro hit veio e não houve aperto */
    ZC_LOCKED,   /* apertou com a janela travada (um aperto anterior a menos de ~30 frames) */
    ZC_BADANIM   /* no frame certo, mas a sua animação naquele momento não permite counter */
};

/* Modos do boneco. */
enum {
    ZC_DUMMY_OFF = 0,
    ZC_DUMMY_SINGLE,  /* um golpe, ritmo fixo */
    ZC_DUMMY_COMBO,   /* o rush combo inteiro em loop */
    ZC_DUMMY_RANDOM,  /* um golpe, intervalo sorteado */
    ZC_DUMMY_STAND,   /* parado */
    ZC_DUMMY_GUARD,   /* só defende */
    ZC_DUMMY_COUNT
};

typedef struct {
    int seq;       /* muda a cada resultado novo */
    int kind;      /* ZC_* */
    int diff;      /* frames: negativo = cedo, positivo = tarde */
    int anim;      /* a animação permitia counter naquele hit */
    int flashSeq;  /* muda a cada primeiro hit de um golpe (o frame certo) */
    int flashAnim;
    int lockout;   /* frames de trava que faltam, 0 = livre */
    int tries, hits, streak, best, counters;
    int autos;     /* counters disparados pelo auto (Cima + Quadrado automático) */
    int teleports; /* defesas automáticas com R2 + R1 segurados (esquiva/guarda no frame do golpe) */
    int guard;     /* online: por que a guarda certeira está (ou não) disponível agora, ver ZC_GUARD_* */
} PortZcView;

#define ZC_GUARD_NOLOCK 0 /* sem lock-on no adversário */
#define ZC_GUARD_READY  1 /* janela da guarda no piso: dá para esquivar agora */
#define ZC_GUARD_RECOVER 2 /* janela aberta ou em recarga */
#define ZC_GUARD_BUSY   3 /* personagem não está livre (hitstun/ação) */

void PortZc_View(PortZcView *out);
void PortZc_ResetStats(void);
void PortZc_GuardState(int d, int lockOn, int window, int free); /* gancho de btl_char_move.c: só lê */

int PortZc_Auto(void);                                  /* ligado na aba Treino (também no online) */
void PortZc_SetAuto(int on);
int PortZc_AutoAllowed(int d, int firstHit, int anim);  /* decide se este primeiro hit merece o auto */
void PortZc_AutoPress(int d);                           /* registra o aperto sintético no frame do hit */

/*
 * Auto Teleport / defesa (R2 + R1 segurados): no frame em que qualquer golpe encosta, corrige o pad deste blank e o
 * rollback refaz o frame. Se a janela do Circle está pronta (livre + lock-on + unk1068/106C/107C no piso), aperta
 * Circle e o próprio BtlMove_UpdateDefenseTimers abre a esquiva do frame (0x1068 golpe comum, 0x106C esquiva livre,
 * 0x1078 quebra-agarre, 0x107C aparo de rush/agarre). No meio de uma string o jogo zera o aperto de guarda quando falta
 * a flag 5 (lock-on, que cai em toda reação a golpe), então nesse caso aperta Cima + Quadrado, a mesma entrada do Auto
 * Z-Counter: a janela 0x1070 não passa por esse portão e o BtlHit_CheckGuard a troca pelo counter (guarda 8). Assim todo
 * contato tem uma defesa, e vale também para golpes pelas costas. `r1r2` é calculado pelo gancho da luta. `guardReady`
 * diz se a janela do Circle está pronta; ele só escolhe a rota (Circle ou Cima + Quadrado), nunca desiste do contato.
 * `mode` é 0 = golpe/rush/agarre, 1 = ki blast (Circle + direção, aparo sem lock-on). Devolve 0 = nada, 1 = offline (o
 * gancho marca a esquiva direto: flags 0x42..0x46 e 0x74/0x75), 2 = online (o pad deste blank foi corrigido e o
 * rollback refaz o frame).
 */
int PortZc_Defend(int d, int r1r2, int guardReady, int mode);

int PortZc_TeleportOn(void);
void PortZc_SetTeleport(int on);

int PortZc_Overlay(void);
int PortZc_Dummy(void);
int PortZc_Period(void);
int PortZc_RefillOn(void);
int PortZc_DummyActive(void);
void PortZc_SetOverlay(int on);
void PortZc_SetDummy(int mode);
void PortZc_SetPeriod(int frames);
void PortZc_SetRefill(int on);

#ifdef __cplusplus
}
#endif

#endif
