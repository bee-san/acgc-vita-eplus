#include "graph.h"

#include "audio.h"
#ifdef TARGET_VITA
#include "vita_frame.h"
#include "vita_shared.h"
#include <psp2/kernel/processmgr.h>
#endif
#ifdef TARGET_PC
#include "pc_diag.h"
#endif
#include "dvderr.h"
#include "famicom_emu.h"
#include "first_game.h"
#include "game.h"
#include "irqmgr.h"
#include "libc64/malloc.h"
#include "libforest/emu64/emu64_wrapper.h"
#include "jsyswrap.h"
#include "libu64/debug.h"
#include "libultra/libultra.h"
#include "m_bgm.h"
#include "m_debug.h"
#include "m_game_dlftbls.h"
#include "m_play.h"
#include "m_prenmi.h"
#include "m_select.h"
#include "m_trademark.h"
#include "m_vibctl.h"
#include "reload_data.h"
#include "player_select.h"
#include "m_actor.h"
#include "save_menu.h"
#include "second_game.h"
#include "sys_dynamic.h"
#include "sys_ucode.h"
#include "zurumode.h"
#include "m_sdcard.h"

GRAPH graph_class;

static int skip_frame; // TODO: this is actually declared in graph_main
static int frame; // TODO: this is actually declared in graph_task_set00


#ifdef TARGET_PC
#define CONSTRUCT_THA_GA(tha_ga, name, name2) (THA_GA_ct((tha_ga), sys_dynamic.name, name2 ## _SIZE * sizeof(Gfx)))
#else
#define CONSTRUCT_THA_GA(tha_ga, name, name2) (THA_GA_ct((tha_ga), sys_dynamic.##name, ##name2##_SIZE * sizeof(Gfx)))
#endif

static void graph_setup_double_buffer(GRAPH* this) {
    bzero(&sys_dynamic, sizeof(dynamic_t));
    sys_dynamic.start_magic = SYSDYNAMIC_START_MAGIC;
    sys_dynamic.end_magic = SYSDYNAMIC_END_MAGIC;

    CONSTRUCT_THA_GA(&this->bg_opaque_thaga, new0, NEW0);
    CONSTRUCT_THA_GA(&this->bg_translucent_thaga, new1, NEW1);
    CONSTRUCT_THA_GA(&this->polygon_opaque_thaga, poly_opa, POLY_OPA);
    CONSTRUCT_THA_GA(&this->polygon_translucent_thaga, poly_xlu, POLY_XLU);
    CONSTRUCT_THA_GA(&this->overlay_thaga, overlay, OVERLAY);
    CONSTRUCT_THA_GA(&this->work_thaga, work, WORK);
    CONSTRUCT_THA_GA(&this->font_thaga, font, FONT);
    CONSTRUCT_THA_GA(&this->shadow_thaga, shadow, SHADOW);
    CONSTRUCT_THA_GA(&this->light_thaga, light, LIGHT);
    CONSTRUCT_THA_GA(&this->new2_thaga, new2, NEW2);

    this->Gfx_list10 = sys_dynamic.new0;
    this->Gfx_list11 = sys_dynamic.new1;
    this->Gfx_list00 = sys_dynamic.poly_opa;
    this->Gfx_list01 = sys_dynamic.poly_xlu;
    this->Gfx_list04 = sys_dynamic.overlay;
    this->Gfx_list05 = sys_dynamic.work;
    this->Gfx_list07 = sys_dynamic.font;
    this->Gfx_list08 = sys_dynamic.shadow;
    this->Gfx_list09 = sys_dynamic.light;
    this->Gfx_list12 = sys_dynamic.new2;

    this->gfxsave = NULL;
}

#define ARE_INIT_PROCS_EQUAL(proc0, proc1) (((void (*)(GAME*))proc0) == ((void (*)(GAME*))proc1))
static int game_get_next_game_dlf_no(GAME* game) {
    void (*next_game_init_proc)(GAME*) = game_get_next_game_init(game);

    if (ARE_INIT_PROCS_EQUAL(next_game_init_proc, first_game_init)) {
        return GAME_DLFTBL_FIRST_GAME;
    } else if (ARE_INIT_PROCS_EQUAL(next_game_init_proc, select_init)) {
        return GAME_DLFTBL_SELECT;
    } else if (ARE_INIT_PROCS_EQUAL(next_game_init_proc, play_init)) {
        return GAME_DLFTBL_PLAY;
    } else if (ARE_INIT_PROCS_EQUAL(next_game_init_proc, second_game_init)) {
        return GAME_DLFTBL_SECOND_GAME;
    } else if (ARE_INIT_PROCS_EQUAL(next_game_init_proc, trademark_init)) {
        return GAME_DLFTBL_TRADEMARK;
    } else if (ARE_INIT_PROCS_EQUAL(next_game_init_proc, player_select_init)) {
        return GAME_DLFTBL_PLAYER_SELECT;
    } else if (ARE_INIT_PROCS_EQUAL(next_game_init_proc, save_menu_init)) {
        return GAME_DLFTBL_SAVE_MENU;
    } else if (ARE_INIT_PROCS_EQUAL(next_game_init_proc, famicom_emu_init)) {
        return GAME_DLFTBL_FAMICOM_EMU;
    } else if (ARE_INIT_PROCS_EQUAL(next_game_init_proc, prenmi_init)) {
        return GAME_DLFTBL_PRENMI;
    } else if (ARE_INIT_PROCS_EQUAL(next_game_init_proc, reload_data_init)) {
        return GAME_DLFTBL_RELOAD_DATA;
    } else {
        return -1;
    }
}

static DLFTBL_GAME* game_get_next_game_dlftbl(GAME* game) {
    int dlf_no = game_get_next_game_dlf_no(game);
    
    if (dlf_no >= 0 && dlf_no < GAME_DLFTBL_NUM) {
        return &game_dlftbls[dlf_no];
    }
    return NULL;
}

extern void graph_ct(GRAPH* this) {
    bzero(this, sizeof(GRAPH));
    this->frame_counter = 0;
    this->cfb_bank = 0;
    SETREG(SREG, 33, GETREG(SREG, 33) & ~2);
    SETREG(SREG, 33, GETREG(SREG, 33) & ~1);
    zurumode_init();
    GRAPH_SET_DOING_POINT(this, CT);
}

extern void graph_dt(GRAPH* this) {
    GRAPH_SET_DOING_POINT(this, DT);
    zurumode_cleanup();
}

static void graph_task_set00(GRAPH* this) {
    ucode_info ucode[2];

    GRAPH_SET_DOING_POINT(this, WAIT_TASK);
    GRAPH_SET_DOING_POINT(this, WAIT_TASK_FINISHED);
    if (ResetStatus < IRQ_RESET_DELAY) {
        this->last_dl = this->Gfx_list05;
        if (this->taskEndCallback != NULL) {
            this->taskEndCallback(this, this->taskEndData);
        }

        if (ResetStatus < IRQ_RESET_DELAY) {
            ucode[0].type = UCODE_TYPE_POLY_TEXT;
            ucode[1].type = UCODE_TYPE_SPRITE_TEXT;
            ucode[0].ucode_p = ucode_GetPolyTextStart();
            ucode[1].ucode_p = ucode_GetSpriteTextStart();
#ifdef TARGET_VITA
            vita_frame_run(ucode, this->Gfx_list05);
#else
            JW_BeginFrame();
            emu64_init();
            emu64_set_ucode_info(2, ucode);
            emu64_set_first_ucode(ucode[0].ucode_p);
            emu64_taskstart(this->Gfx_list05); /* work data */
#ifdef TARGET_PC
            {
                extern int pc_emu64_frame_cmds, pc_emu64_frame_tri_cmds, pc_emu64_frame_vtx_cmds;
                extern int pc_gx_draw_call_count;
                PC_DIAG(5, "emu64 stats: cmds=%d tri=%d vtx=%d gl_draws=%d\n",
                        pc_emu64_frame_cmds, pc_emu64_frame_tri_cmds, pc_emu64_frame_vtx_cmds,
                        pc_gx_draw_call_count);
            }
#endif
            emu64_cleanup();
            JW_EndFrame();
#endif
            frame++;
        }
    }
}

static int graph_draw_finish(GRAPH* this) {
    int err;
    OPEN_DISP(this);

    gSPBranchList(NOW_WORK_DISP++, this->Gfx_list10); // work -> bg_opa
    gSPBranchList(NOW_BG_OPA_DISP++, this->Gfx_list08); // bg_opa -> shadow
    gSPBranchList(NOW_SHADOW_DISP++, this->Gfx_list11); // shadow -> bg_xlu
    gSPBranchList(NOW_BG_XLU_DISP++, this->Gfx_list00); // bg_xlu -> poly_opa
    gSPBranchList(NOW_POLY_OPA_DISP++, this->Gfx_list01); // poly_opa -> poly_xlu
    gSPBranchList(NOW_POLY_XLU_DISP++, this->Gfx_list09); // poly_xlu -> light
    gSPBranchList(NOW_LIGHT_DISP++, this->Gfx_list07); // light -> font
    gSPBranchList(NOW_FONT_DISP++, this->Gfx_list12); // font -> new2
    gSPBranchList(NOW_NEW2_DISP++, this->Gfx_list04); // new2 -> overlay
    gDPPipeSync(NOW_OVERLAY_DISP++);
    gDPFullSync(NOW_OVERLAY_DISP++);
    gSPEndDisplayList(NOW_OVERLAY_DISP++);

    CLOSE_DISP(this);
    err = FALSE;

    SYSDYNAMIC_OPEN();
    if (!SYSDYNAMIC_CHECK_START()) {
        _dbg_hungup(__FILE__, 449);
    }

    if (!SYSDYNAMIC_CHECK_END()) {
        err = TRUE;
        _dbg_hungup(__FILE__, 457);
    }
    SYSDYNAMIC_CLOSE();

    if (THA_GA_isCrash(&this->polygon_opaque_thaga)) {
        err = TRUE;
    }

    if (THA_GA_isCrash(&this->polygon_translucent_thaga)) {
        err = TRUE;
    }

    if (THA_GA_isCrash(&this->overlay_thaga)) {
        err = TRUE;
    }

    if (THA_GA_isCrash(&this->font_thaga)) {
        err = TRUE;
    }

    if (THA_GA_isCrash(&this->shadow_thaga)) {
        err = TRUE;
    }

    if (THA_GA_isCrash(&this->light_thaga)) {
        err = TRUE;
    }

    if (THA_GA_isCrash(&this->new2_thaga)) {
        err = TRUE;
    }

    if (THA_GA_isCrash(&this->bg_opaque_thaga)) {
        err = TRUE;
    }

    if (THA_GA_isCrash(&this->bg_translucent_thaga)) {
        err = TRUE;
    }

    return err;
}

static void do_soft_reset(GAME* game) {
    SoftResetEnable = FALSE;
    mBGM_reset();
    mVibctl_reset();
    sAdo_SoftReset();
    ResetTime = osGetTime();
    ResetStatus = IRQ_RESET_PRENMI;
}

static void reset_check(GRAPH* this, GAME* game) {
    if (SoftResetEnable && osShutdown) {
        do_soft_reset(game);
    }
}

static void graph_main(GRAPH* this, GAME* game) {
    game->disable_prenmi = FALSE;
#ifdef TARGET_VITA
    vita_frame_wait_worker();
    Actor_lit_cache_reset();
#endif
    graph_setup_double_buffer(this);
    game_get_controller(game);

    if (ZURUMODE2_ENABLED()) {
        S_CRV32SET(GETREG(CRV, 32));
    }

    game->disable_display = FALSE;
    GRAPH_SET_DOING_POINT(this, GAME_MAIN);
    PC_DIAG(10, "graph_main: calling game_main (exec=%p)\n", (void*)game->exec);
#if defined(TARGET_VITA) && defined(VITA_DEBUG)
    {
        unsigned int gm0 = sceKernelGetProcessTimeLow();
        game_main(game);
        vita_timing.gamemain_us = sceKernelGetProcessTimeLow() - gm0 + 1;
    }
#else
    game_main(game);
#endif
    PC_DIAG(10, "graph_main: game_main returned, frame_counter=%d\n", this->frame_counter);
    GRAPH_SET_DOING_POINT(this, GAME_MAIN_FINISHED);
    if (ResetStatus < IRQ_RESET_DELAY) {
        if (game->disable_display == FALSE) {
            if (graph_draw_finish(this) == FALSE) {
                GRAPH_SET_DOING_POINT(this, TASK_SET);
                graph_task_set00(this);
                GRAPH_SET_DOING_POINT(this, TASK_SET_FINISHED);
                this->frame_counter++;
                PC_DIAG(10, "graph2: task_set done, frame_counter=%d\n", this->frame_counter);

                if ((GETREG(SREG, 33) & 1) != 0) {
                    SETREG(SREG, 33, GETREG(SREG, 33) & ~1);
                }
            }
        }
    }

    PC_DIAG(10, "graph2: before audio+reset, frame_counter=%d\n", this->frame_counter);
    if (GETREG(SREG, 20) < 2) {
        GRAPH_SET_DOING_POINT(this, AUDIO);
#ifdef TARGET_PC
        {
            static jmp_buf audio_jmpbuf;
            pc_crash_set_jmpbuf(&audio_jmpbuf);
            if (setjmp(audio_jmpbuf) != 0) {
                printf("[PC] CRASH in sAdo_GameFrame! addr=0x%08X data=0x%08X\n",
                       pc_crash_get_addr(), pc_crash_get_data_addr());
            } else {
                sAdo_GameFrame();
            }
            pc_crash_set_jmpbuf(NULL);
        }
#elif defined(TARGET_VITA) && defined(VITA_DEBUG)
        {
            unsigned int a0 = sceKernelGetProcessTimeLow();
            sAdo_GameFrame();
            vita_timing.audio_us = sceKernelGetProcessTimeLow() - a0;
        }
#else
        sAdo_GameFrame();
#endif
        GRAPH_SET_DOING_POINT(this, AUDIO_FINISHED);
    }

    reset_check(this, game);
    PC_DIAG(10, "graph2: reset_check done\n");

    if (ResetStatus == IRQ_RESET_PRENMI && game->disable_prenmi == FALSE) {
        GAME_GOTO_NEXT(game, prenmi, PRENMI);
    }
}

extern void graph_proc(void* arg) {
    GRAPH* __graph = &graph_class;
    DLFTBL_GAME* dlftbl = &game_dlftbls[GAME_DLFTBL_FIRST_GAME];
    int dlf_no = GAME_DLFTBL_FIRST_GAME;
    graph_ct(&graph_class);
    OSReport("[PC] graph_proc: graph_ct done\n");

    while (dlftbl != NULL) {
        size_t size = dlftbl->alloc_size;
        OSReport("[PC] graph_proc: malloc(%u) for game\n", (unsigned)size);
        GAME* game = (GAME*)malloc(size);
        OSReport("[PC] graph_proc: malloc returned %p\n", (void*)game);
        game_class_p = game;
        bzero(game, size);
        GRAPH_SET_DOING_POINT(__graph, GAME_CT);
        game_ct(game, dlftbl->init, __graph, dlf_no);
        emu64_refresh();
#ifdef TARGET_VITA
        // free orphaned GL textures from the prior game state. moved out
        // of emu64_refresh which also fires on dialog open/close
        extern void pc_gx_texture_cache_invalidate(void);
        pc_gx_texture_cache_invalidate();
#endif
        GRAPH_SET_DOING_POINT(__graph, GAME_CT_FINISHED);
        OSReport("[PC] graph_proc: entering main loop\n");

        while (game_is_doing(game)
#ifdef TARGET_PC
               && g_pc_running
#endif
        ) {
            PC_DIAG(10, "graph_proc: loop top, game=%p\n", (void*)game);
            if (!dvderr_draw()) {
                graph_main(__graph, game);
            } else if (OSGetResetSwitchState()) {
                __osResetSwitchPressed = TRUE;
            } else if (__osResetSwitchPressed) {
                osShutdownStart(OS_RESET_SHUTDOWN);
            }
        }

        dlftbl = game_get_next_game_dlftbl(game);
        dlf_no = game_get_next_game_dlf_no(game);
        GRAPH_SET_DOING_POINT(__graph, GAME_18);
        GRAPH_SET_DOING_POINT(__graph, GAME_DT);
        game_dt(game);
        GRAPH_SET_DOING_POINT(__graph, GAME_DT_FINISHED);
        free(game);
        game_class_p = NULL;
#ifdef TARGET_PC
        if (!g_pc_running) break;
#endif
    }

    graph_dt(__graph);
}
