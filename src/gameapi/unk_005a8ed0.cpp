// from lsw2 legogame/gameaiscript.cpp

#include "../nu2api/nucore/common.h"
#include <string.h>
typedef struct AIANTINODE_s AIANTINODE;
typedef struct AIAREA_s AIAREA;
typedef struct AICREATURE_s AICREATURE;
typedef struct AILOCATOR_s AILOCATOR;
typedef struct AIPATH_s AIPATH;
typedef struct AIPATHCNX_s AIPATHCNX;
typedef struct AIPATHNODE_s AIPATHNODE;
typedef struct AIPATHSYS_s AIPATHSYS;
typedef struct AISTATE_s AISTATE;
struct CHARACTERANIM_CONFIG;
struct CHARACTER_EFFECT_CONFIG;
struct CHARACTER_MODEL_LAYERS;
struct DETONATOR_s;
typedef struct GAMEANIMOBJ_s GAMEANIMOBJ;
struct GAMEPAD;
struct GIZBUILDIT;
typedef struct gizforce_config_s GIZFORCE_CONFIG;
struct GIZMOBLOWUP;
struct GIZMO_LEVER;
typedef struct nuanimdatachunk_s NUANIMDATACHUNK;
typedef struct nuclipobject_s NUCLIPOBJECT;
typedef struct nudisplaylist_s NUDISPLAYLIST;
typedef struct nufrustrum_s NUFRUSTRUM;
typedef struct nugobj_s NUGOBJ;
typedef struct nuinstance_s NUINSTANCE;
typedef struct nuinstanim_s NUINSTANIM;
typedef struct numtlgeomref_s NUMTLGEOMREF;
typedef struct nuportal_s NUPORTAL;
typedef struct nuprelight_s NUPRELIGHT;
typedef struct nurndritem_s NURNDRITEM;
typedef struct nuroom_s NUROOM;
typedef struct nusortpri_s NUSORTPRI;
typedef struct nuspecial_s NUSPECIAL;
typedef struct nuspecialobject_s NUSPECIALOBJECT;
typedef struct nuvec4_s NUVEC4;
struct PLAYERCHARACTERCONFIG;
struct TORPEDOPACKET;
struct TUBE;
typedef int NUANG;

typedef struct nuvec_s {
    float x;
    float y;
    float z;
} NUVEC;

typedef struct numtx_s {
    float _00, _01, _02, _03;
    float _10, _11, _12, _13;
    float _20, _21, _22, _23;
    float _30, _31, _32, _33;
} NUMTX;

typedef struct nulistlnk_s {
    struct nulistlnk_s *next;
    struct nulistlnk_s *prev;
} NULISTLNK;

typedef struct nulisthdr_s {
    NULISTLNK *head;
    NULISTLNK *tail;
} NULISTHDR;

typedef struct numtl_s NUMTL;
typedef struct nugscn_s NUGSCN;
typedef struct nudisplayscene_s NUDISPLAYSCENE;
typedef struct nuglobalrndrstate_s NUGLOBALRNDRSTATE;

typedef struct nucolour3_s {
    float r;
    float g;
    float b;
} NUCOLOUR3;

typedef struct nurndrstate_s {
    int gs_bot;
    int gs_top;
    NUMTL *mtl;
    u16 unused;
    unsigned char *mpg;
    int tid;
    int gs_ptr;
    u16 texture_slots;
    i16 konst_id;
    int global_id;
    i16 lights_id;
    i16 lights_type;
    i16 lights_specular_id;
    i16 lights_fx_id;
    i16 camera_id;
    i16 fog_id;
    i16 vertexgroups_id;
    i16 reflection_id;
} NURNDRSTATE;

struct nuglobalrndrstate_s {
    NURNDRSTATE state;
    void *light_state;
    NUCOLOUR3 ambient_intensity;
    NUVEC light_direction[3];
    NUCOLOUR3 light_intensity[3];
    float global_specular;
    NUMTX specular_mtx;
    NUVEC specular_intensity;
    void *lights_state_diffuse;
    void *lights_state_specular;
    void *lights_state_fx;
    unsigned int const_alpha_enabled;
    float const_alpha;
    NUMTL *const_alpha_mtl;
    unsigned int const_tint_enabled;
    NUCOLOUR3 const_tint;
    void *camera_state;
    NUMTX view;
    float proj_00;
    float proj_11;
    float proj_22;
    float proj_23;
    float proj_32;
    void *fog_state;
    int fog_enabled;
    float fog_near;
    float fog_far;
    unsigned int fog_rgba;
    float fog_density;
    void *konst_state;
    float vpx;
    float vpy;
    float vpw;
    float vph;
    int reflection;
    void *reflection_state;
    int pad[2];
};

typedef struct nudisplaylistitem_s {
    unsigned char type;
    unsigned char id;
    u16 size;
    void *next;
    unsigned int p[2];
} NUDISPLAYLISTITEM;

typedef struct nubounds_s {
    int nspheres;
    int nbounds;
    NUVEC4 *spheres;
    NUVEC4 *boxes;
} NUBOUNDS;

struct nudisplayscene_s {
    char *name;
    int nitems;
    NUDISPLAYLISTITEM *items;
    int CRC;
    int nclip_objects;
    NUCLIPOBJECT *clip_objects;
    u16 *nclip_items;
    u16 *cliptags;
    int *tagoffset;
    unsigned int *mtl_clip;
    float *clip_range;
    float *farclip;
    unsigned char *clip_used[2];
    NUBOUNDS bounds; /* boxes: a min/max (or centre/extents) pair per special */
    char *visibility_flags;
    unsigned int nmtls;
    NUMTL **mtls;
    NUDISPLAYLIST **dlist_mtls;
    unsigned char *mtl_used[2];
    int nsort_pris;
    NUSORTPRI *sort_pris;
    unsigned int nstaticinstances;
    int nspecials;
    NUSPECIALOBJECT *specials;
    unsigned int used_this_frame : 1;
    unsigned int dynamic_used_this_frame : 1;
    unsigned int scene_used_this_frame : 1;
    unsigned int sorted_this_frame : 1;
    unsigned int scene_supports_instancing : 1;
    unsigned int mtl_layer_mask : 8;
    unsigned int is_a_clone : 1;
    unsigned int bounds_version : 1;
    unsigned int buffer : 1;
    unsigned int scene_specials : 1;
    unsigned int pad : 15;
    NUGSCN *gscene;
    void *ps;
    NUGLOBALRNDRSTATE *local_state;
    unsigned int NumInstances;
    unsigned char *SpecialFlags;
    struct numtlanimset_s *mtl_anims;
};

typedef struct nuportalinfo_s {
    int nportals;
    NUPORTAL *portals;
    int nrooms;
    NUROOM *rooms;
    int ninstances;
    i16 *instances;
    int nplanes;
    NUVEC4 *planes;
    int npoints;
    NUVEC *points;
    int nportal_index;
    i16 *portal_index;
    NUFRUSTRUM *frustra[16];
    int nfrustra;
    int camera_roomid;
    int max_depth;
    int version;
} NUPORTALINFO;

typedef struct nuprelightinfo_s {
    int ngobjs;
    int nfgeoms;
    int ngeoms;
    int nvtx;
    i16 *geommtl;
    i16 *gobjgeom;
    i16 *fgeommtl;
    i16 *fgobjgeom;
    unsigned int *gobjvtxindex;
    void *vtx; /* NUVTX_PRELIGHT, 0x20 bytes each */
    int nface;
    i16 *findex;
    void *face;
    struct nucolourref_s *indices;
    int nlights[4];
    NUPRELIGHT *lights[4];
    int nmtls;
    void *mtls; /* NUPRELIGHTMTL, 0x70 bytes each */
    unsigned int nlight_sets;
    float gamma;
    float brightness;
    float ambient;
    int pad;
} NUPRELIGHTINFO;

typedef struct nuvisibility_s {
    int nobjects;
    void *octree;
    void *boxtree;
    void *occlusion;
    void *shadows;
    void *InstTree;
    NUPORTALINFO *portalsys;
    unsigned char *PortalVisiFlags; /* one bit per instance */
    unsigned char *visibuff;
    unsigned char *visiflags;
    unsigned int clipping_done : 1;
    unsigned int shadows_done : 1;
    unsigned int octree_done : 1;
    unsigned int boxtree_done : 1;
    unsigned int InstTree_done : 1;
    unsigned int portals_done : 1;
    unsigned int pad : 26;
} NUVISIBILITY;

typedef struct nucolourref_s {
    unsigned int *addr;
    int count;
    unsigned int cols;
} NUCOLOURREF;

typedef struct nugspline_s {
    i16 len;
    i16 ptsize;
    char *name;
    char *pts;
} NUGSPLINE;

struct nugscn_s {
    int *tids;
    int numtid;
    NUMTL **mtls;
    int nummtl;
    int numgobj;
    NUGOBJ **gobjs;
    int numinstance;
    NUINSTANCE *instances;
    int numspecial;
    NUSPECIAL *specials;
    int numsplines;
    NUGSPLINE *splines;
    char *nametable;
    char unknown_034[0x40 - 0x34];
    int multirender_current; /* cleared each frame */
    NUINSTANIM *instanimblock;
    NUMTX *prev_eval_mtx; /* one per instance animation */
    struct nuanimdata_s **instanimdata;
    i16 ninstanims;
    i16 ninstanimdata;
    int numinstanceixs;
    i16 *instanceixs;
    int unknown_5c;
    void **unknown_60;
    int unknown_64;
    void **unknown_68;
    i16 crossfade;
    i16 crossfaderate;
    int crossfadegobj;
    int crossfadefirst;
    NUCOLOURREF *crossfadecref;
    int do_crossfade;
    int use_crossfade_alpha;
    int crossfade_alpha;
    int crossfade_darken;
    int numtexanims;
    struct nutexanim_s *texanims;
    i16 *texanim_tids;
    int unknown_98;
    NUPORTALINFO portalinfo;
    NUPRELIGHTINFO prelight_info;
    void *appvisi;
    NUBOUNDS bounds;
    char unknown_1a4[0x1b4 - 0x1a4];
    NUDISPLAYSCENE *display_list;
    int nbinary;
    char **binary_names;
    void **binary_blocks;

    int ntextures;
    void **textures; /* Direct3D textures, laid over the file's texture descriptions */
    int nvbs;
    void **vbs; /* vertex buffers, by the id in a NUGEOM */
    int nibs;
    void **ibs; /* index buffers */
    int owns_gobjs;
    NUVISIBILITY visibility; /* placed by PortalVisiFlags at 0x1fc */
    void *KdTerrainBlock;
    void *TerrainKd;
    void *DynoBlock;
    struct DynoSetData *DynoBlock2; /* gameapi/DynoSDK/Engine/DynoSetData.h */
};

typedef struct nuhspecial_s {
    NUGSCN *scene;
    NUSPECIAL *special;
    NUSPECIALOBJECT *special_obj;
} NUHSPECIAL;

typedef struct AISCRIPT_s AISCRIPT;
typedef struct AIREFSCRIPT_s AIREFSCRIPT;
typedef struct APIOBJECT_s APIOBJECT;
typedef struct AIPACKET_s AIPACKET;

typedef struct AIPATHINFO_s {
    AIPATH *path;
    AIPATHCNX *cnx;
    unsigned char dir;
    unsigned char pad;
    u16 gameflags;
    u16 nextcheck;
    u16 onpath : 1;
    u16 onpathlast : 1;
    u16 checkedroute : 1;
    u16 narrow_path : 1;
    float dist;
    float width;
} AIPATHINFO;

typedef struct AISCRIPTPROCESSSTACK_s {
    float complexparams[4];
    unsigned char firsttimestate;
    unsigned char forcecomplexeval;
} AISCRIPTPROCESSSTACK;

typedef struct AISCRIPTPROCESS_s {
    AISCRIPT *base_aiscript;
    AISCRIPT *aiscript;
    AISTATE *aistate;
    NULISTLNK *aiactionlnk;
    AISTATE *new_aistate;
    float scriptparams[4];
    float script_timer;
    AISCRIPTPROCESSSTACK paramstack[2];
    unsigned int firsttimeaction : 1;
    AIREFSCRIPT *active_refscripts[4];
    int nactive_refscripts;
    unsigned char action_data1;
    unsigned char action_data2;
    u16 action_data6;
    void *action_data3;
    float action_data4;
    float action_data5;
    NUVEC action_pos;
    AIPATHINFO action_pathinfo;
    float action_timer;
    unsigned char interrupt_priority;
    unsigned char interrupt_id;
    u16 action_data7;
    float interrupt_timer;
    AISTATE *interrupt_state;
} AISCRIPTPROCESS;

struct AIREFSCRIPT_s {
    NULISTLNK lnk;
    char *name;
    AISCRIPT *script;
    char *returnstatename;
    AISTATE *returnstate;
    unsigned int checkglobalscripts : 1;
    unsigned int checklevelscripts : 1;
    NULISTHDR conditions;
};

typedef struct AISCRIPTPARAMS_s {
    char *name;
    float default_value;
} AISCRIPTPARAMS;

struct AISCRIPT_s {
    NULISTLNK lnk;
    char *name;
    char *derived_from;
    NULISTHDR states;
    AISCRIPTPARAMS scriptparams[4];
    AISTATE *base;
    unsigned int levelscript : 1;
    unsigned int needs_deriving : 1;
    unsigned int derived_from_level_script : 1;
    NULISTHDR refscripts;
};

typedef struct AIROW_s {
    AIPATHINFO pathinfo;
    NUVEC p;
    NUANG roty;
    AIPATHCNX *nextcnx;
    unsigned char nextdir;
    unsigned char alive;
    char pad[2];
    unsigned int clockwise : 1;
    unsigned int turning : 1;
} AIROW;

typedef struct AIGROUP_s {
    APIOBJECT *leader;
    i16 rotspeed;
    unsigned char nrows;
    unsigned char nmembers;
    unsigned char nacross;
    unsigned char pad[3];
    APIOBJECT *members[16];
    int alive;
    unsigned int used : 1;
    unsigned int can_respawn : 1;
    unsigned int reversed : 1;
    unsigned int in_formation : 1;
    unsigned int row_turning : 1;
    AIROW rows[4];
    float r;
    float xspacing;
    float zspacing;
    float maxspeed;
} AIGROUP;

typedef struct AISYS_s {
    VARIPTR buff;
    VARIPTR endbuff;
    int buffsize;
    AIPATHSYS *aipathsys;
    int ncreatures;
    AICREATURE *creatures;
    NULISTHDR aiscripts;
    int nlocators;
    AILOCATOR *locators;
    int nareas;
    AIAREA *areas;
    AIGROUP groups[16];
    int nantinodes;
    AIANTINODE *antinodes;
    unsigned char nextareacheck;
    unsigned char goody_ix;
    i16 done_reset : 1;
    i16 set_some_baddy_working_opponents : 1;
    void *gameaisys;
    APIOBJECT *player;
    APIOBJECT *player2;
    NUGSCN *scene;
} AISYS;

struct AIPACKET_s {
    AISCRIPTPROCESS processor;            /* 0x000 script_processor */
    APIOBJECT *apiobj;                    /* 0x0ac owner */
    APIOBJECT *nearest_opponent;          /* 0x0b0 */
    float nearest_opponent_range;         /* 0x0b4 nearest_opponent_metric */
    APIOBJECT *working_nearest_opponent;  /* 0x0b8 pending_nearest_opponent */
    float working_nearest_opponent_range; /* 0x0bc pending_nearest_metric */
    APIOBJECT *opponent;                  /* 0x0c0 */
    float opponent_rng;                   /* 0x0c4 opponent_metric */
    APIOBJECT *working_opponent;          /* 0x0c8 pending_opponent */
    float working_opponent_rng;           /* 0x0cc pending_opponent_metric */
    u64 knows_about;                      /* 0x0d0 */
    NUVEC goalp;                          /* 0x0d8 movement_destination */
    float goalr;                          /* 0x0e4 movement_stopping_distance */
    NUVEC movep;                          /* 0x0e8 movement_position */
    float mover;                          /* 0x0f4 mover_height */
    i16 insidenodeix;                     /* 0x0f8 inside_path_node */
    i16 anim_override[2];                 /* 0x0fa animation_override_from, animation_override_to */
    u64 typemask;                         /* 0x100 route_mask_low, route_mask_high */
    unsigned char creatdataix;            /* 0x108 creature_index */
    unsigned char jumpmode;               /* 0x109 path_connection_state */
    u16 routesavailable;                  /* 0x10a available_routes */
    unsigned char current_route;          /* 0x10c */
    unsigned char next_route;             /* 0x10d */
    unsigned char state;                  /* 0x10e reset_mode */
    unsigned char speed;                  /* 0x10f goal_speed_mode */
    unsigned char control_system;         /* 0x110 movement_stopped */
    unsigned char pad1;
    unsigned char pad2;
    unsigned char pad3;
    u64 dont_avoid_mask;        /* 0x118 */
    AIGROUP *group;             /* 0x120 */
    unsigned char groupix;      /* 0x124 group_member_index */
    unsigned char column;       /* 0x125 group_column */
    unsigned char row;          /* 0x126 group_row */
    unsigned char nextdir;      /* 0x127 movement_target_direction */
    AIAREA *area;               /* 0x128 */
    AILOCATOR *locator;         /* 0x12c */
    NUVEC aipos;                /* 0x130 terrain_origin */
    AIPATHINFO pathinfo;        /* 0x13c path_info */
    NUVEC pathpos;              /* 0x154 last_path_position */
    AIPATHNODE *goalnode;       /* 0x160 goal_path_node */
    float goalrange;            /* 0x164 movement_instruction_parameter */
    AIPATHNODE *jumptonode;     /* 0x168 path_target, special_move_node */
    AIPATHCNX *nextcnx;         /* 0x16c movement_target */
    float antinode_timer;       /* 0x170 */
    AIPATHCNX *icnx_from;       /* 0x174 intersection_connection */
    AIPATHCNX *icnx_to;         /* 0x178 intersection_target_connection */
    NUVEC intersection_left;    /* 0x17c right_diversion */
    NUVEC intersection_right;   /* 0x188 left_diversion */
    AILOCATOR *respawn_locator; /* 0x194 */
    NUVEC dest_pos;             /* 0x198 fallback_destination */
    float dest_radius;          /* 0x1a4 fallback_stopping_distance */
    float dest_goalrange;       /* 0x1a8 movement_parameter */
    AIPATHINFO dest_pathinfo;   /* 0x1ac fallback_path_info */
    NUVEC *facepos;             /* 0x1c4 movement_look_target */

    union { /* 0x1c8 */
        unsigned int flags;

        struct {
            unsigned int movemode : 3;
            unsigned int ignore_speed : 1;
            unsigned int intersection_clockwise : 1;
            unsigned int intersection_left_valid : 1;
            unsigned int intersection_right_valid : 1;
            unsigned int ignore_wallsplines : 1;
            unsigned int check_wallsplines : 1;
            unsigned int clockwise : 1;
            unsigned int circling : 1;
            unsigned int opponent_is_threat : 1;
            unsigned int working_opponent_is_threat : 1;
            unsigned int can_be_opponent : 1;
            unsigned int been_spotted : 1;
            unsigned int antinode_clockwise : 1;
            unsigned int started_processing : 1;
            unsigned int requires_los : 1;
            unsigned int zero_acceleration : 1;
            unsigned int no_min_speed : 1;
            unsigned int special_route_cannot_reach_destination : 1;
            unsigned int stuck_not_got_capability : 1;
            unsigned int stuck_path_cnx_blocked : 1;
            unsigned int stuck_dont_jump_now : 1;
            unsigned int commander : 1;
            unsigned int dont_do_path_check : 1;
            unsigned int move_range_type : 2;
            unsigned int move_range_returning : 1;
            unsigned int can_teleport : 1;
            unsigned int pre_special_move : 1;
            unsigned int mid_special_move : 1;
        };
    };

    union { /* 0x1cc */
        unsigned int navigation_flags;
        unsigned int going_to_special_move_cnx : 1;
    };

    float move_range;             /* 0x1d0 movement_target_radius */
    unsigned int capabilities;    /* 0x1d4 */
    unsigned int stuck_cnx_flags; /* 0x1d8 frame_state */
    unsigned int n_times_spawned; /* 0x1dc respawn_count */
    float spawn_timer;            /* 0x1e0 spawn_delay */
    float speed_override;         /* 0x1e4 */
    float time_off_path;          /* 0x1e8 */
};

struct APIOBJECT_s {
    void *objptr;                                   // 0x000
    AIPACKET *ai;                                   // 0x004
    unsigned char pad_008[0x58];                    // 0x008
    struct CHARACTER_MODEL_LAYERS *character_model; // 0x060
    struct characterdata_s *character_data;         // 0x064
    u16 yrot;                                       // 0x068
    u16 move_yrot;                                  // 0x06a
    NUVEC pos;                                      // 0x06c
    NUVEC vel;                                      // 0x078
    NUVEC old_vel;                                  // 0x084
    unsigned char pad_090[0x2c];                    // 0x090
    float RADIUS;                                   // 0x0bc
    unsigned char pad_0c0[0xc8];                    // 0x0c0
    NUVEC min;                                      // 0x188
    NUVEC max;                                      // 0x194
    unsigned char pad_1a0[0x24];                    // 0x1a0
    NUVEC last_safe_pos;                            // 0x1c4
    NUVEC previous_pos;                             // 0x1d0
    NUVEC respawn_pos;                              // 0x1dc
    float stuck_time;                               // 0x1e8
    float bounds_radius;                            // 0x1ec
    float bounds_half_height;                       // 0x1f0
    unsigned char pad_1f4[4];                       // 0x1f4
    u64 collision_identity_mask;                    // 0x1f8
    u64 collision_contact_mask;                     // 0x200
    unsigned int flags;                             // 0x208
    unsigned int used : 1;
    unsigned int dontpush : 1;
    unsigned int stopped : 1;
    unsigned int shadow_terrain : 1;
    unsigned int flat_terrain : 1;
    unsigned int no_terrain : 1;
    unsigned int dont_use_shadow_terrain : 1;
    unsigned int player_control : 1;
    unsigned int ai_override_control : 1;
    unsigned int dont_range_check_los : 1;
    unsigned int dont_check_los : 1;
    unsigned int can_see_behind : 1;
    unsigned int on : 1;
    unsigned int got_lastsafepathpos : 1;
    unsigned int is_jumping : 1;
    unsigned int forceflag : 1;
    unsigned int terrupdatemom : 1;
    unsigned int ignore_antinodes : 1;
    unsigned int interacting_with_antinode : 1;
    unsigned int full_path_search_off : 1;
    unsigned char pad_210[0xc];            // 0x210
    NUHSPECIAL ignore_platforms_antinodes; // 0x21c
    unsigned char pad_228[0x10];           // 0x228
    float vel_mag;                         // 0x238
    float xz_vel;                          // 0x23c
    float viewdistance;                    // 0x240
    float heardistance;                    // 0x244
    float maxviewheight;                   // 0x248
    float minviewheight;                   // 0x24c
    float visibility_extension;            // 0x250
    unsigned char pad_254[0x36];           // 0x254
    u16 unk_28a;                           // 0x28a yrot in saga-pc
    unsigned char pad_28c[2];              // 0x28c
    i16 platform;                          // 0x28e
    signed char player_id;                 // 0x290
    signed char ground;                    // 0x291
    unsigned char pad_292[6];              // 0x292
    unsigned char drawn;                   // 0x298
    unsigned char pad_299[2];              // 0x299
    signed char dead;                      // 0x29b
    unsigned char pad_29c;                 // 0x29c
    unsigned char objid;                   // 0x29d
    unsigned char pad_29e[4];              // 0x29e
    u16 push_priority;                     // 0x2a2
    u16 priority_pushed_by;                // 0x2a4
    APIOBJECT *no_collision_obj;           // 0x2a8
    u64 no_collision_mask;                 // 0x2b0
};

typedef void CHECKANTINODEFN(APIOBJECT *apiobj, AIANTINODE *antinode, NUVEC *dp, float min_dist_apart);
typedef void GLOBALCHARACTERRENDER(NUVEC *position, i16 angle, int character, int unused, struct EDCREATURE_s *creature);
typedef int AIBIGJUMPTODESTINATION(APIOBJECT *apiobj, NUVEC *dest);
typedef void GAMEAILOAD(struct AISYS_s *aisys, int version, NUGSCN *scene, VARIPTR *buff, VARIPTR *endbuff);
typedef int PREPARINGFORSPECIALMOVE(AIPACKET *ai, APIOBJECT *apiobj, int ground);
typedef float AICONDITIONFN(AISYS *aisys, AISCRIPTPROCESS *processor, AIPACKET *ai, char *arg, void *varg);
typedef int AIACTIONFN(AISYS *aisys, AISCRIPTPROCESS *processor, AIPACKET *ai, char **params, int nparams, int init, float dt);
typedef struct rndrstream_s RNDRSTREAM;

typedef struct numtlattrib_s {
    unsigned int alpha : 4;
    unsigned int filter : 2;
    unsigned int fx : 2;
    unsigned int utc : 2;
    unsigned int vtc : 2;
    unsigned int cull : 2;
    unsigned int zmode : 2;
    unsigned int lighting : 2;
    unsigned int colour : 1;
    unsigned int fill : 1;
    unsigned int atst : 3;
    unsigned int aref : 8;
    unsigned int afail : 2;
    unsigned int uvmode : 1;
    unsigned int ot : 1;
    unsigned int shade : 1;
    unsigned int date : 1;
    unsigned int datm : 1;
    unsigned int trackskin : 1;
    unsigned int only2d : 1;
    unsigned int fastblend : 1;
    unsigned int sortpri : 1;
    unsigned int stencil_shadows : 2;
    unsigned int sticky : 1;
    unsigned int mtl_layers : 8;
    unsigned int unknown_54 : 1;
    unsigned int pad : 9;
} NUMTLATTRIB;

struct numtl_s {
    i16 used : 1;
    i16 fromblock : 1;
    i16 intalloc : 1;
    i16 zupd : 1;
    i16 renderplane : 8;
    i16 pad : 4;
    i16 unknown_02;
    NURNDRITEM *rs;
    NUMTLGEOMREF *unknown_08;
    NUMTLGEOMREF *unknown_0c;
    NUMTLGEOMREF *unknown_10; /* a list of them */
    int unknown_14[(0x24 - 0x14) / 4];
    unsigned char unknown_24; /* copied to render items (NuMtlAddRndrItemEx) */
    unsigned char unknown_25;
    i16 unknown_26;
    struct numtl_s *snext;
    struct numtl_s *slast;
    struct numtl_s *next; /* the next pass of a multi-pass material */
    int unknown_34[2];
    NUDISPLAYLIST *dlist_mtl; /* the material's list in a dynamic scene */
    NUMTLATTRIB attrib;
    NUCOLOUR3 ambient;
    NUCOLOUR3 diffuse;
    float power;

    union {
        int unknown_64;
        float unknown_64f;
    };

    float unknown_68; /* scaled for "misc/things.nup" (NuGScnLoadFix) */
    float unknown_6c;
    void **anim_textures;
    float alpha;
    i16 tid;
    i16 sort_pri;
    i16 K;
    unsigned char L;
    unsigned char uanmmode;
    unsigned char vanmmode;
    unsigned char unknown_81[3];
    float du;
    float dv;
    float su;
    float sv;
    int unknown_94[(0x9c - 0x94) / 4];
    char context;
    unsigned char fxid;       /* the shader effect: 0x81 and 0x85 are specular */
    unsigned char special_id; /* index into nurndr_forced_mtl_table */
    unsigned char unknown_9f;
    unsigned int fb_mask;
    int unknown_a4[(0xac - 0xa4) / 4];
    float uoffset;
    float voffset;
};

typedef struct nujointanim_s NUJOINTANIM;
typedef void nurndrburst_fn(RNDRSTREAM *rs, NUMTX *mtx, int outcode);
struct GameObject_s;

typedef struct ANIMPACKET {
    float current_time;          /* 0x00 */
    float previous_time;         /* 0x04 */
    float blend_elapsed;         /* 0x08 */
    float blend_duration;        /* 0x0c */
    float blend_source_time;     /* 0x10 */
    float blend_target_time;     /* 0x14 */
    float idle_total_time;       /* 0x18 */
    float idle_animation_time;   /* 0x1c */
    float idle_animation_limit;  /* 0x20 */
    unsigned int unknown_24[6];  /* 0x24 */
    unsigned char flags;         /* 0x3c */
    unsigned char blending;      /* 0x3d */
    i16 blend_source_animation;  /* 0x3e */
    i16 blend_target_animation;  /* 0x40 */
    i16 animation_index;         /* 0x42 */
    i16 previous_animation;      /* 0x44 */
    i16 requested_animation;     /* 0x46 */
    i16 idle_animation;          /* 0x48 */
    i16 previous_idle_animation; /* 0x4a */
    unsigned char reversed_4c;   /* 0x4c */
    unsigned char reversed_4d;   /* 0x4d */
    unsigned char reversed_4e;   /* 0x4e */
    unsigned char unknown_4f;    /* 0x4f */
    i16 unknown_50;              /* 0x50 */
    i16 overlay_animation;       /* 0x52 */
} ANIMPACKET;

typedef struct rtldata_s {
    void *lgt_ptr[3];
    float lgt_i[3];
    void *amb_lgt_ptr[3];
    float amb_lgt_i[3];
    void *algt_ptr[3];
    float algt_i[3];
    int antilight_cnt;
    void *shadow_rtl;
    NUVEC shadow_d;
    float shadow_i;
    NUVEC old_shadow_d;
    float old_shadow_i;
    float shadow_blend;
    u16 shadow_uid;
    u16 pad;
    NUCOLOUR3 cols[3];
    NUVEC dirs[3];
    NUCOLOUR3 amb;
    NUCOLOUR3 last_cols[3];
    NUVEC last_dirs[3];
    NUCOLOUR3 last_amb;
    float blend;
    NUVEC shadow_dir;
    float shadow_intensity;
    NUVEC specular_dir;
    float specular_intensity;
} RTLDATA;

typedef struct characterdata_s {                    // size 0x48
    i32 name_id;                                    // 0x000
    u32 model_flags;                                // 0x004
    char *dir;                                      // 0x008
    char *name;                                     // 0x00c
    CHARACTERANIM_CONFIG *animations;               // 0x010
    void (*move_fn)(struct GameObject_s *);         // 0x014
    void (*animate_fn)(struct GameObject_s *);      // 0x018
    void (*post_animate_fn)(struct GameObject_s *); // 0x01c
    PLAYERCHARACTERCONFIG *game_character;          // 0x020
    struct CHARACTER_EFFECT_CONFIG *effects;        // 0x024
    f32 scaled_radius;                              // 0x028
    f32 collision_radius;                           // 0x02c
    f32 bottom;                                     // 0x030
    f32 top;                                        // 0x034
    f32 model_scale;                                // 0x038
    u8 flags;                                       // 0x03c
    unsigned char pad_03d[1];                       // 0x03d
    i16 icon_model;                                 // 0x03e
    u32 ai_path_capabilities;                       // 0x040
    u32 extra_flags;                                // 0x044
} CHARACTERDATA;

typedef struct CHARACTER_SHADOW_RESET_SLOT {
    NUVEC position;
    u16 x_rotation;
    u16 z_rotation;
    float opacity;
} CHARACTER_SHADOW_RESET_SLOT;

typedef struct CHARACTER_SHADOW_PACKET {
    CHARACTER_SHADOW_RESET_SLOT shadows[5];
} CHARACTER_SHADOW_PACKET;

typedef struct SPLINEPOS {
    struct nugspline_s *spline; /* 0x00 */
    i16 segment;                /* 0x04 */
    signed char looping;        /* 0x06 */

    union { /* 0x07 */
        unsigned char reached_end;
        unsigned char finished;
    };

    union { /* 0x08 */
        float segment_distance;
        float distance;
    };

    float segment_length; /* 0x0c */
    NUVEC position;       /* 0x10 */

    union { /* 0x1c */
        float along;
        float normalized_position;
    };
} SPLINEPOS;

typedef struct SOCKROT {
    u16 x;
    u16 y;
} SOCKROT;

struct nugspline_s;
struct nugscn_s;

typedef struct SOCKPOSITION {
    unsigned char unknown_00; /* 0x00 */
    signed char sock_index;   /* 0x01 */
    i16 segment;              /* 0x02 */
    float ratio;              /* 0x04 */
    NUVEC midpoint;           /* 0x08 */
    NUVEC camera_position;    /* 0x14 */
    SOCKROT camera_rotation;  /* 0x20 */

    union { /* 0x24 */
        SOCKROT midpoint_rotation;

        struct {
            u16 midpoint_pitch;
            u16 heading;
        };
    };

    i16 next_segment;            /* 0x28 */
    signed char candidate_count; /* 0x2a */
    unsigned char flags;         /* 0x2b */
    float distance;              /* 0x2c */
    float normalized_distance;   /* 0x30 */
    unsigned int candidate_mask; /* 0x34 */
} SOCKPOSITION;

struct nujointanim_s {
    float rx;
    float ry;
    float rz;
    float tx;
    float ty;
    float tz;
    float sx;
    float sy;
    float sz;
    i16 max_rx;
    i16 max_ry;
    i16 max_rz;
    i16 min_rx;
    i16 min_ry;
    i16 min_rz;
    unsigned char joint_id;
    unsigned char flags;
    unsigned char pad[2];
};

typedef struct nuanimdata_s {
    float time;
    char *node_name;
    int nchunks;
    NUANIMDATACHUNK **chunks;
} NUANIMDATA;

struct GIZSPINNER_s;
struct PART_s;
struct bolt_s;
struct zipup_s;

typedef struct OBJECT_LIGHT_STATE_GAME {
    NUVEC ambient;
    NUVEC intensity[3];
    NUVEC direction[3];
} OBJECT_LIGHT_STATE_GAME;

typedef struct player_force_los_slot_s {
    float times[384];
} FORCELOSSLOT;

typedef struct PLAYERPACKET {
    CHARACTER_SHADOW_PACKET shadows;                   /* 0x000 */
    SOCKROT sock_angles;                               /* 0x064 */
    struct player_coin_packet_s *coin_packet;          /* 0x068 */
    struct player_force_los_slot_s *gizforce_los_info; /* 0x06c */
    int *gizforce_blocked;                             /* 0x070, a bit for each force object that is out of sight */
    NUMTX locator_matrices[16];                        /* 0x074 */

    union { /* 0x474 */

        struct {
            NUVEC external_force;
            NUVEC launch_origin;
            NUVEC context_position_offset;
            NUVEC camera_screen_position; /* where the camera sees it, z is negative behind the camera */
        };

        struct { /* the zip-up context: the path from where the player grabbed on to the landing */
            NUVEC entry;
            NUVEC start;
            NUVEC swing;
            NUVEC landing;
        } zipup;
    };

    NUVEC glow_position;                   /* 0x4a4 */
    NUVEC unknown_4b0;                     /* 0x4b0 */
    NUVEC attack_target_position;          /* 0x4bc */
    NUVEC attack_target_velocity;          /* 0x4c8 */
    struct GAMEPAD *pad;                   /* 0x4d4 */
    SOCKPOSITION *previous_sock_position;  /* 0x4d8 */
    struct TORPEDOPACKET *torpedo;         /* 0x4dc */
    struct gizforce_s *gizforce_target;    /* 0x4e0 */
    struct zipup_s *attached_zipup;        /* 0x4e4 */
    NUMTX *throw_matrix;                   /* 0x4e8, where the object that is thrown is */
    NUHSPECIAL *throw_special;             /* 0x4ec */
    struct gizforce_s *force_opponent;     /* 0x4f0 */
    struct PART_s *incoming_part;          /* 0x4f4 */
    struct PART_s *blocked_part;           /* 0x4f8 */
    struct PART_s *force_part;             /* 0x4fc */
    struct GIZBUILDIT *buildit;            /* 0x500 */
    struct GameObject_s *collision_target; /* 0x504 */

    union { /* 0x508 */
        struct GameObject_s *takeover_source;
        struct GameObject_s *rider;
    };

    struct GameObject_s *takeover_owner; /* 0x50c */

    union { /* 0x510 what the character works with in its context */
        void *grapple;
        struct GIZMOBLOWUP *carried_blowup;
        struct GIZSPINNER_s *pushed_spinner;
        struct PART_s *force_throw_part;
        struct TUBE *attached_tube;
        struct GIZMO_LEVER *lever;
        struct panel_movement_s *panel;
        struct TELEPORT_CONFIG *teleport;
        struct DETONATOR_s *detonator;
    };

    void *sabre_streaks[4][2];             /* 0x514 */
    struct GameObject_s *force_target;     /* 0x534 */
    struct GameObject_s *block_attacker;   /* 0x538 */
    struct GameObject_s *incoming_melee;   /* 0x53c */
    struct GameObject_s *incoming_special; /* 0x540 */
    struct bolt_s *incoming_bolt;          /* 0x544 */
    struct bolt_s *blocked_bolt;           /* 0x548 */
    struct obstacle_s *obstacle;           /* 0x54c, the one it pulls the lever of */

    union { /* 0x550 */
        int spawn_state;
        struct gizforce_s *thrown_force;
    };

    struct gizforce_s *force_in_reach;              /* 0x554 */
    struct gizforce_s *throw_highlight;             /* 0x558 */
    struct GameObject_s *throw_target;              /* 0x55c */
    void *glow_object;                              /* 0x560 */
    void *glow_pending;                             /* 0x564 */
    struct GameObject_s *airborne_collision_target; /* 0x568 */
    unsigned int force_action_target;               /* 0x56c */
    float context_timer;                            /* 0x570 */
    float last_countdown_second;                    /* 0x574 */
    float context_duration;                         /* 0x578 */
    float shield_scale;                             /* 0x57c */
    float shield_timer;                             /* 0x580 */
    float communicate_blend;                        /* 0x584 */
    float weapon_scale;                             /* 0x588 */
    float weapon_scale_rate;                        /* 0x58c */
    float sabre_collision_radius;                   /* 0x590 */
    float delayed_turn_timer;                       /* 0x594 */
    float combo_input_timer;                        /* 0x598 */
    float unknown_59c;                              /* 0x59c */
    float quick_shoot_timer;                        /* 0x5a0 */
    float torpedo_fire_cooldown;                    /* 0x5a4 */
    float ground_contact_grace_timer;               /* 0x5a8 */
    float jump_reentry_timer;                       /* 0x5ac */
    float unknown_5b0;                              /* 0x5b0 */
    float hud_icon_timer;                           /* 0x5b4 */
    float unknown_5b8[3];                           /* 0x5b8 */
    float surface_flag8_scale;                      /* 0x5c4 */
    float unknown_5c8[4];                           /* 0x5c8 */
    float terrain_origin_floor_offset;              /* 0x5d8 */
    float glow_alpha;                               /* 0x5dc */
    float glow_target;                              /* 0x5e0 */
    float glow_recovery;                            /* 0x5e4 */
    float glow_radius;                              /* 0x5e8 */
    float glow_hold;                                /* 0x5ec */
    float engine_level;                             /* 0x5f0 */
    float turn_braking;                             /* 0x5f4 */
    float fall_recovery_timer;                      /* 0x5f8 */
    float unknown_5fc;                              /* 0x5fc */
    float nearby_floor_distance;                    /* 0x600 */
    float input_toggle_hold_time;                   /* 0x604 */
    float unknown_608;                              /* 0x608 */
    float keep_time;                                /* 0x60c */
    float fall_animation_timer;                     /* 0x610 */
    float use_cooldown;                             /* 0x614 */
    float fall_hover_height;                        /* 0x618 */
    float pre_reset_hover_height;                   /* 0x61c */
    float hover_blend;                              /* 0x620 */
    float sabre_contact_sfx_timer;                  /* 0x624 */
    float platform_push_timer;                      /* 0x628 */
    float speed_boost;                              /* 0x62c */
    float thrust_effect_scale;                      /* 0x630 */
    float takeover_timer;                           /* 0x634 */
    float arrow_blend;                              /* 0x638 */
    float block_cooldown;                           /* 0x63c */
    float boundary_turn_timer;                      /* 0x640 */
    float pre_terrain_speed;                        /* 0x644 */
    float post_terrain_speed;                       /* 0x648 */
    NUVEC reset_velocity;                           /* 0x64c */
    int dynamic_light_id;                           /* 0x658 */
    u16 unknown_65c;                                /* 0x65c */
    u16 force_heading;                              /* 0x65e, to the force object */
    u16 unknown_660;                                /* 0x660 */
    u16 unknown_662;                                /* 0x662 */
    u16 unknown_664;                                /* 0x664 */
    i16 context_animation;                          /* 0x666 */
    i16 queued_context_animation;                   /* 0x668 */
    i16 previous_block_animation;                   /* 0x66a */
    i16 alternate_animation;                        /* 0x66c */
    i16 held_movement_animation;                    /* 0x66e */
    i16 released_movement_animation;                /* 0x670 */
    i16 movement_lean_angle;                        /* 0x672 */
    i16 secondary_lean_angle;                       /* 0x674 */
    i16 tertiary_lean_angle;                        /* 0x676 */

    /* the bits of saga-pc's flags_e20 and context_variant_flags are here, at other places */
    union { /* 0x678 */
        unsigned int flags_e20;

        struct {
            unsigned int : 4;
            unsigned int unknown_e20_4 : 1;
            unsigned int unknown_e20_5 : 1;
            unsigned int update_skipped : 1; /* a vehicle that waits for a player */
            unsigned int combo_in_time : 1;
            unsigned int : 2;
            unsigned int mind_trick : 1; /* the force push only confuses its victim */
            unsigned int force_highlight_only : 1;
            unsigned int : 4;
            unsigned int flags_e20_bit_16 : 1;
            unsigned int unknown_e20_17 : 1;
            unsigned int combo_ended : 1;
            unsigned int weapon_out : 1;
            unsigned int combo_waiting : 1;
            unsigned int unknown_e20_21 : 1;
            unsigned int unknown_e20_22 : 1;
            unsigned int combo_input_latched : 1;
            unsigned int unknown_e20_24 : 1;
            unsigned int unknown_e20_25 : 1;
            unsigned int : 2;
            unsigned int unknown_e20_28 : 1;
            unsigned int unknown_e20_29 : 1;
            unsigned int unknown_e20_30 : 1;
        };
    };

    union { /* 0x67c */
        u16 flags_e24;

        struct {
            u16 : 1;
            u16 origin_joint_was_ready : 1;
            u16 : 3;
            u16 weapon_was_out : 1; /* before the punch */
            u16 : 4;
            u16 boundary_turn : 1;
            u16 teleport_reverse : 1; /* from the start of the teleport's spline to its end */
            u16 loop_turn : 1;
            u16 locators_updated : 1;
        };
    };

    i16 glow_model;                      /* 0x67e */
    unsigned char effect_noise[4];       /* 0x680 */
    unsigned char combo_stage;           /* 0x684 */
    unsigned char glow_kind;             /* 0x685 */
    unsigned char glow_pending_kind;     /* 0x686 */
    unsigned char blocked_attack_stage;  /* 0x687 */
    unsigned char jump_sequence;         /* 0x688 */
    unsigned char action_movement_state; /* 0x689 */
    unsigned char block_latch;           /* 0x68a */
    unsigned char unknown_68b;           /* 0x68b */
    unsigned char shot_latched;          /* 0x68c, the bolt of this shot has gone */
    unsigned char jump_variant_state;    /* 0x68d */
    unsigned char weapon_draw_state;     /* 0x68e */
    unsigned char unknown_68f;           /* 0x68f, 0xff at a reset */
    unsigned char sabre_flags;           /* 0x690, SABRE_ */
    unsigned char sabre_damage;          /* 0x691 */
    unsigned char unknown_692;           /* 0x692 */
    unsigned char unknown_693;           /* 0x693 */
    unsigned char wall_run_state;        /* 0x694 */
    unsigned char shield_hitpoints;      /* 0x695 */
    unsigned char saved_hitpoints;       /* 0x696 */
    unsigned char context_phase;         /* 0x697 */

    union { /* 0x698 */
        unsigned char big_jump_animation;
        unsigned char buildit_speed; /* how many pieces it has built since it started */
    };

    unsigned char unknown_699[2];          /* 0x699 */
    unsigned char landing_followup;        /* 0x69b */
    unsigned char takeover_turn_direction; /* 0x69c */
    unsigned char combo_branch;            /* 0x69d */
    unsigned char in_narrow_socket;        /* 0x69e */

    union { /* 0x69f */
        unsigned char tag_flags;

        struct {
            unsigned char tag_flags_0 : 1;
            unsigned char falling_together : 1;
            unsigned char landing_together : 1;
        };
    };

    signed char shot_bolt;         /* 0x6a0, the kind of the bolt to shoot after the animation, -1 */
    signed char character_context; /* 0x6a1 */
    signed char slam_effect;       /* 0x6a2, -1 without one */
    unsigned char combo_style;     /* 0x6a3 */
    signed char tag_player_index;  /* 0x6a4 */
    unsigned char raw_surface;     /* 0x6a5, as ShadowInfo gives it */
    unsigned char unknown_6a6;     /* 0x6a6 */
    signed char blade_index;       /* 0x6a7 */
    signed char blade_colours[4];  /* 0x6a8, into BladeTab, -1 without a streak */
} PLAYERPACKET;

typedef struct GameObject_s {
    struct GameObject_s *objptr;             /* 0x000 */
    AIPACKET *ai;                            /* 0x004 */
    ANIMPACKET anim_packet;                  /* 0x008 */
    float anim_overlay_weight;               /* 0x05c */
    CHARACTER_MODEL_LAYERS *character_model; /* 0x060 */
    CHARACTERDATA *character_data;           /* 0x064 */
    u16 facing_angle;                        /* 0x068 */
    u16 movement_facing_angle;               /* 0x06a */
    NUVEC position;                          /* 0x06c */
    NUVEC velocity;                          /* 0x078 */
    NUVEC previous_velocity;                 /* 0x084 */
    NUVEC collision_position;                /* 0x090 */
    NUVEC start_position;                    /* 0x09c */
    NUVEC initial_position;                  /* 0x0a8 */
    float scaled_radius;                     /* 0x0b4 */
    float origin_scale;                      /* 0x0b8 */
    float collision_radius;                  /* 0x0bc */
    float collision_half_height;             /* 0x0c0 */
    float scaled_height;                     /* 0x0c4 */
    NUMTX transform;                         /* 0x0c8 */
    NUMTX draw_secondary_mtx;                /* 0x108 */
    NUMTX draw_tertiary_mtx;                 /* 0x148 */
    NUVEC collision_min;                     /* 0x188 */
    NUVEC collision_max;                     /* 0x194 */
    NUVEC upper_position;                    /* 0x1a0 */
    NUVEC lower_position;                    /* 0x1ac */
    NUVEC collision_origin;                  /* 0x1b8 */
    NUVEC last_safe_position;                /* 0x1c4 */
    NUVEC previous_position;                 /* 0x1d0 */
    NUVEC respawn_position;                  /* 0x1dc */
    float respawn_timer;                     /* 0x1e8 */
    float bounds_radius;                     /* 0x1ec */
    float bounds_half_height;                /* 0x1f0 */
    unsigned char unknown_01e4[4];           /* 0x1f4 */
    u64 collision_identity_mask;             /* 0x1f8 */
    u64 collision_contact_mask;              /* 0x200 */

    union { /* 0x208 */
        unsigned int flags_1f8;

        struct {
            unsigned int : 10;
            unsigned int creature : 1;
        };
    };

    union { /* 0x20c */
        unsigned char flags_1fc;
        u16 flags_1fc_half;
        unsigned int flags_1fc_word;

        struct {
            unsigned int flags_1fc_bit_0 : 1;
            unsigned int flags_1fc_bit_1 : 1;
            unsigned int flags_1fc_bits_2_6 : 5;
            unsigned int player_controlled : 1;
            unsigned int ai_controlled : 1;
            unsigned int : 3;
            unsigned int character : 1;
            unsigned int flags_1fc_bit_13 : 1;
            unsigned int in_jump_context : 1;
        };
    };

    union { /* 0x210 */
        NUVEC movement_direction;

        struct {
            float movement_direction_x;
            unsigned char unknown_0204[4];
            float movement_direction_z;
        };
    };

    NUHSPECIAL collision_special;                          /* 0x21c */
    float previous_floor_height;                           /* 0x228 */
    float floor_height;                                    /* 0x22c */
    float water_height;                                    /* 0x230 */
    float roof_height;                                     /* 0x234 */
    float velocity_magnitude;                              /* 0x238 */
    float horizontal_velocity_magnitude;                   /* 0x23c */
    float view_distance;                                   /* 0x240 */
    float hear_distance;                                   /* 0x244 */
    float max_view_height;                                 /* 0x248 */
    float min_view_height;                                 /* 0x24c */
    float ai_visibility_extension;                         /* 0x250 */
    NUVEC previous_animation_root;                         /* 0x254 */
    NUVEC previous_blend_target_root;                      /* 0x260 */
    float previous_animation_root_time;                    /* 0x26c */
    float previous_blend_target_root_time;                 /* 0x270 */
    CHARACTERANIM_CONFIG *previous_animation_root_info;    /* 0x274 */
    CHARACTERANIM_CONFIG *previous_blend_target_root_info; /* 0x278 */
    NUVEC animation_root_delta;                            /* 0x27c */
    u16 pitch_angle;                                       /* 0x288 */
    u16 movement_angle;                                    /* 0x28a */
    u16 roll_angle;                                        /* 0x28c */
    i16 supporting_platform_id;                            /* 0x28e */

    union { /* 0x290, -1 when no player controls the object */
        unsigned char player_slot;
        signed char player_index;
    };

    unsigned char ground_flags;          /* 0x291 */
    unsigned char previous_ground_flags; /* 0x292 */
    signed char ground_layer;            /* 0x293 */
    signed char roof_surface_id;         /* 0x294 */
    signed char floor_surface;           /* 0x295 */
    unsigned char in_water;              /* 0x296 */
    unsigned char water_intersects;      /* 0x297 */
    unsigned char model_draw_result;     /* 0x298 */
    unsigned char effect_flags;          /* 0x299 */
    unsigned char unknown_028a;          /* 0x29a */
    unsigned char dead;                  /* 0x29b */
    unsigned char origin_joint_ready;    /* 0x29c */
    unsigned char object_id;             /* 0x29d */
    u16 surface_effect_count;            /* 0x29e */
    u16 surface_effect_id;               /* 0x2a0 */
    u16 ai_collision_priority;           /* 0x2a2 */
    u16 ai_resolved_collision_priority;  /* 0x2a4 */
    struct APIOBJECT_s *collision_link;  /* 0x2a8 */

    u64 collision_exclusion_mask; /* 0x2b0 */

    AIPACKET ai_packet;      /* 0x2b8 */
    RTLDATA lighting_packet; /* 0x4a8 */

    union { /* 0x5ec */
        OBJECT_LIGHT_STATE_GAME lighting_state;

        struct {
            unsigned char unknown_61c[0xc];
            NUVEC light_intensity[2]; /* 0x5f8 */
        };
    };

    union { /* 0x640 */
        SOCKPOSITION sock_position;

        struct {
            unsigned char unknown_0670;
            signed char sock_index;
            unsigned char unknown_672[0x24];
            u16 sock_heading; /* 0x666 */
        };
    };

    NUVEC contact_position; /* 0x678 */
    NUVEC contact_normal;   /* 0x684 */

    union { /* 0x690 */
        unsigned int contact_material_word;
        unsigned char contact_material[4];
    };

    NUVEC script_target_position;          /* 0x694 */
    NUVEC previous_script_target_position; /* 0x6a0 */
    SPLINEPOS movement_spline_position;    /* 0x6ac */
    NUVEC movement_spline_offset;          /* 0x6cc */
    float movement_spline_lateral_speed;   /* 0x6d8 */
    PLAYERPACKET player;                   /* 0x6dc */

    union { /* 0xd88 */
        struct GameObject_s *aim_target;
        struct GameObject_s *script_fire_target;
    };

    union { /* 0xd8c */
        struct GameObject_s *reciprocal_target;
        struct GameObject_s *takeover_target;
    };

    void (*tag_object_callback)(struct GameObject_s *); /* 0xd90 */
    NUVEC *context_target_position;                     /* 0xd94 */
    u64 seen_opponents;                                 /* 0xd98 */
    u64 excluded_opponents;                             /* 0xda0 */
    struct GameObject_s *alert_target;                  /* 0xda8 */
    float alert_timer;                                  /* 0xdac */
    float unknown_db0;                                  /* 0xdb0 */
    float unknown_db4;                                  /* 0xdb4 */
    float run_speed_override;                           /* 0xdb8 */
    float walk_speed_override;                          /* 0xdbc */
    float unknown_dc0[2];                               /* 0xdc0 */
    float camera_blocked_time;                          /* 0xdc8, since the camera sees it or does not */

    union { /* 0xdcc */
        unsigned int portal_flags;

        struct {
            unsigned int portal_flags_low : 18;
            unsigned int in_portal : 1;
            unsigned int in_portal_flag : 1;
            unsigned int portal_flags_high : 12;
        };

        struct {
            unsigned char combat_flags;
            unsigned char combat_flags2;
            unsigned char combat_flags3;
            unsigned char combat_flags4;
        };

        struct {
            unsigned int : 2;
            unsigned int keep_weapon_out : 1;
            unsigned int : 1;
            unsigned int can_hit_force_objects : 1;
            unsigned int : 1;
            unsigned int can_attack : 1;
            unsigned int : 7;
            unsigned int engage_predictive : 1;
            unsigned int : 1;
            unsigned int respawnable : 1;
            unsigned int respawn_at_origin : 1;
            unsigned int : 3;
            unsigned int tag_disabled : 1;
            unsigned int catch_up_forbidden : 1;
            unsigned int cannot_drop_in : 1;
            unsigned int unknown_dcc_24 : 1;
            unsigned int can_shoot_obstructions : 1;
            unsigned int : 1;
            unsigned int prefers_players : 1;
        };
    };

    union { /* 0xdd0 */
        unsigned int flags_ef0;

        struct {
            unsigned char bolt_flags;
            unsigned char unknown_ef1;
            unsigned char turning_flags;
            unsigned char flags_ef3;
        };

        struct {
            unsigned int bolts_dont_get_deflected_back : 1;
            unsigned int dont_move : 1;
            unsigned int dont_set_stopped_flag : 1;
            unsigned int : 2;
            unsigned int deflect_players_part : 1;
            unsigned int : 2;
            unsigned int doomed_escape_take_damage : 1;
            unsigned int still_take_hit : 1;
            unsigned int jump_slams : 1; /* 0x400 */
            unsigned int : 1;
            unsigned int walk_backwards : 1;
            unsigned int head_turn_restricted : 1;
            unsigned int : 2;
            unsigned int camera_blocked_now : 1;
            unsigned int camera_blocked : 1;
            unsigned int flags_ef0_bit_18 : 1;
            unsigned int invulnerable : 1;
            unsigned int can_pull_levers : 1;
            unsigned int not_with_party : 1;
            unsigned int : 5;
            unsigned int can_take_over : 1;
            unsigned int : 2;
            unsigned int can_be_carried : 1;
            unsigned int flags_ef0_bit_31 : 1;
        };
    };

    union { /* 0xdd4 */
        unsigned int flags_ef4;
        unsigned char ai_update_flags;

        struct {
            unsigned int : 2;
            unsigned int no_time_based_update : 1;
            unsigned int : 1;
            unsigned int awkward_shape_override : 1;
            unsigned int previous_model_draw_result : 1;
            unsigned int being_towed : 1;
            unsigned int ignore_slide_terrain : 1;
            unsigned int flags_ef4_bit_8 : 1;
            unsigned int spline_follow_terrain : 1;
        };
    };

    int route_frame_state;                        /* 0xdd8 */
    float unknown_ddc;                            /* 0xddc */
    float offscreen_time;                         /* 0xde0 */
    AILOCATOR *doomed_escape_locator;             /* 0xde4 */
    NUVEC target_velocity;                        /* 0xde8 */
    NUVEC surface_normal;                         /* 0xdf4 */
    NUVEC facing_direction;                       /* 0xe00 */
    NUJOINTANIM joint_overrides[3];               /* 0xe0c */
    NUVEC *head_target;                           /* 0xea8 */
    NUVEC head_target_position;                   /* 0xeac */
    float head_target_timer;                      /* 0xeb8 */
    float head_target_delay;                      /* 0xebc */
    float character_bottom;                       /* 0xec0 */
    float character_top;                          /* 0xec4 */
    float collision_scale;                        /* 0xec8 */
    float collision_radius_unscaled;              /* 0xecc */
    float spawn_protection_timer;                 /* 0xed0 */
    float collision_y_scale;                      /* 0xed4 */
    float death_timer;                            /* 0xed8 */
    float death_delay;                            /* 0xedc */
    float invulnerable_timer;                     /* 0xee0 */
    float reflection_height;                      /* 0xee4 */
    float vehicle_hit_timer;                      /* 0xee8 */
    float ai_update_distance;                     /* 0xeec */
    float shadow_opacity;                         /* 0xef0 */
    float shadow_radius;                          /* 0xef4 */
    float gravity_height;                         /* 0xef8, from the script, 1e9 for none */
    float scale_override;                         /* 0xefc, the same */
    struct CABLE_s *cable;                        /* 0xf00 */
    unsigned int flags_1044;                      /* 0xf04 */
    unsigned int layer_mask;                      /* 0xf08 */
    unsigned int extra_layer_mask;                /* 0xf0c */
    i16 terrain_contact_mask;                     /* 0xf10 */
    u16 shadow_pitch;                             /* 0xf12 */
    u16 shadow_roll;                              /* 0xf14 */
    u16 surface_pitch;                            /* 0xf16 */
    u16 surface_roll;                             /* 0xf18 */
    u16 shadow_joint_mask;                        /* 0xf1a */
    u16 tilt_target_pitch;                        /* 0xf1c */
    u16 tilt_target_roll;                         /* 0xf1e */
    u16 previous_movement_angle;                  /* 0xf20 */
    i16 id;                                       /* 0xf22 */
    i16 unknown_f24;                              /* 0xf24, the character that it looks for a route with, -1 */
    i16 portal_room;                              /* 0xf26 */
    i16 terrain_platform_id;                      /* 0xf28 */
    i16 excluded_platform_id;                     /* 0xf2a */
    i16 level_object_index;                       /* 0xf2c */
    unsigned char contact_count;                  /* 0xf2e */
    unsigned char use_model_origin;               /* 0xf2f */
    signed char movement_mode;                    /* 0xf30 */
    unsigned char reflection_enabled;             /* 0xf31 */
    unsigned char reflection_active;              /* 0xf32 */
    unsigned char joint_override_count;           /* 0xf33 */
    unsigned char max_hitpoints;                  /* 0xf34 */
    signed char current_hp;                       /* 0xf35 */
    signed char head_target_priority;             /* 0xf36 */
    unsigned char unknown_f37;                    /* 0xf37 */
    unsigned char helmet;                         /* 0xf38, HELMET_* */
    unsigned char creature_set;                   /* 0xf39 */
    unsigned char helper_type;                    /* 0xf3a */
    unsigned char helper_wait;                    /* 0xf3b */
    float special_move_timer;                     /* 0xf3c */
    struct GameObject_s *opponent;                /* 0xf40, the opponent that a script gave it */
    struct GameObject_s *last_attacker;           /* 0xf44 */
    struct snake_body_s *snake_body;              /* 0xf48 */
    void (*move_override)(struct GameObject_s *); /* 0xf4c */
    float ai_elapsed_time;                        /* 0xf50, since its last update */
    NUVEC ai_update_position;                     /* 0xf54 */
    float ai_vertical_velocity;                   /* 0xf60 */
    unsigned int unknown_f64;                     /* 0xf64 */
} GAMEOBJECT;

typedef struct bolt_s {
    GAMEOBJECT *owner;          /* 0x000 */
    NUMTX orientation;          /* 0x004 */
    NUMTX effect_orientation;   /* 0x044 */
    NUVEC position;             /* 0x084 */
    NUVEC previous_position;    /* 0x090 */
    NUVEC velocity;             /* 0x09c */
    NUVEC direction;            /* 0x0a8 */
    NUVEC ray_end;              /* 0x0b4 */
    float scale;                /* 0x0c0 */
    float time;                 /* 0x0c4 */
    float speed;                /* 0x0c8 */
    float lifetime;             /* 0x0cc */
    float radius;               /* 0x0d0 */
    float collision_radius;     /* 0x0d4 */
    float ray_time;             /* 0x0d8 */
    float ray_radius;           /* 0x0dc */
    float floor_height;         /* 0x0e0 */
    float reflection_height;    /* 0x0e4 */
    float acceleration_y;       /* 0x0e8 */
    unsigned int flags;         /* 0x0ec, BOLT_ */
    u16 surface_x_rotation;     /* 0x0f0 */
    u16 surface_z_rotation;     /* 0x0f2 */
    u16 unknown_f4;             /* 0x0f4 */
    i16 hit_platform;           /* 0x0f6 */
    i16 hit_debris;             /* 0x0f8 */
    unsigned char active;       /* 0x0fa */
    unsigned char type_id;      /* 0x0fb */
    unsigned char drawn;        /* 0x0fc */
    unsigned char hit_flags;    /* 0x0fd */
    signed char impact_surface; /* 0x0fe */
    signed char deflected_by;   /* 0x0ff, the mini kit that the bolt comes back from */
    NUVEC bounds_min;           /* 0x100 */
    NUVEC bounds_max;           /* 0x10c */
    NUVEC hit_normal;           /* 0x118 */
} BOLT;

typedef int nurdpgetvarfn(char *name, float *fval, int *ival);
typedef void PartFn_Extra(struct PART_s *part);
typedef void PartFn_Deflect(struct PART_s *part);
typedef void PartFn_Impact(struct PART_s *part);
typedef void PartFn_Move(struct PART_s *part, float dt);
typedef void PartFn_Collide(struct PART_s *part);
typedef void PartFn_Kill(struct PART_s *part, int mode);
typedef void PartFn_Update(struct PART_s *part);
typedef void PartFn_Stop(struct PART_s *part);
typedef void PartFn_Stolen(struct PART_s *part);
typedef int PartFn_Draw(struct PART_s *part);

typedef struct PART_s {
    NUMTX mtx;
    NUMTX lastmtx;
    NUVEC mom;
    NUVEC min;
    NUVEC max;
    NUVEC impact_pos;
    NUVEC impact_norm;
    NUVEC target_pos;
    NUVEC start_pos;
    void *owner;
    void *target;
    float target_radius;
    float radius;
    float collide_radius;
    float gravity;
    float bounce;
    float height;
    float time;
    float scaletime;
    float life;
    float lifeleft;
    float maxlifeleft;
    unsigned int flags;
    int rotate_x;
    int rotate_y;
    int rotate_z;
    int rotate_variation_x;
    int rotate_variation_y;
    int rotate_variation_z;
    int rotate_speed_x;
    int rotate_speed_y;
    int rotate_speed_z;
    int rotate_speed[2];
    u16 xrot;
    u16 yrot;
    u16 zrot;
    i16 i_obj;
    i16 gdeb;
    unsigned char rotate_axis[2];
    unsigned int active : 1;
    unsigned int stopped : 1;
    unsigned int impact : 1;
    unsigned int lit : 1;
    unsigned int impacted_platform : 1;
    unsigned int scaledir : 2;
    unsigned int use_target_pos : 1;
    unsigned int doomed : 1;
    unsigned int on_screen : 1;
    unsigned int been_on_screen : 1;
    unsigned int damageGoodie : 1;
    unsigned int damageBaddie : 1;
    unsigned int tinted : 1;
    unsigned int misc1 : 1;
    NUHSPECIAL hspecial;
    NUHSPECIAL *ptr_hspecial;
    NUGOBJ *gobj;
    NUCOLOUR3 lcol[3];
    NUVEC ldir[3];
    NUVEC lamb;
    PartFn_Extra *ExtraFn;
    PartFn_Move *MoveFn;
    PartFn_Deflect *DeflectFn;
    PartFn_Impact *ImpactFn;
    PartFn_Collide *CollideFn;
    PartFn_Kill *KillFn;
    PartFn_Update *UpdateFn;
    PartFn_Stop *StopFn;
    PartFn_Stolen *StolenFn;
    PartFn_Draw *DrawFn;
    int local_gdeb_emitter;
    int *gdeb_emitter;
    int *gdeb_light;
    int gdeb_trail1;
    int gdeb_trail2;
    float gdeb_trail1_persec;
    float gdeb_trail2_persec;
    int gdeb_impact;
    int gdeb_die;
    int gpart_impact;
    int terrainId;
    u16 damage;
    signed char id;
    signed char ignoreId;
    char firstframe;
    signed char hit_tertype;
    unsigned char owner_flags;
    signed char player_id;
    float general_float;
    void *streak;
    float draw_scale;
    char pad_to_16b[8];
} PART;

struct PLAYERPACKET;
struct obstacle_s;
struct GIZFORCEGROUP;

typedef struct gizforce_s {
    unsigned char active : 1;  /* 0x00, it is visible */
    unsigned char visible : 1; /* on the screen */
    unsigned char unknown_00_2 : 1;
    unsigned char unknown_00_3 : 1; /* its pickups have been thrown out */
    unsigned char unknown_00_4 : 4;
    signed char height; /* 0x01, in its stack, -1 without one */
    signed char room;   /* 0x02 */
    unsigned char unknown_03;
    i16 index;          /* 0x04, in WORLDINFO.forces */
    i16 platform;       /* 0x06, -1 without one */
    char *name;         /* 0x08 */
    NUHSPECIAL special; /* 0x0c */
    NUVEC *origin;      /* 0x18, where the special is in the level's scene */
    float playback;     /* 0x1c, how far the animation is */

    union {        /* 0x20 */
        u16 flags; /* 0x100: complete */

        struct {
            unsigned char finished : 1;
            unsigned char unknown_20_1 : 1;
            unsigned char unknown_20_2 : 1;
            unsigned char unknown_20_3 : 5;
            unsigned char complete : 1; /* 0x21 */
            unsigned char unknown_21_1 : 1;
            unsigned char unknown_21_2 : 2;
            unsigned char being_used : 1;
            unsigned char unknown_21_5 : 1;
            unsigned char unknown_21_6 : 2;
        };
    };

    unsigned char unknown_22[2];
    NUHSPECIAL second_special;        /* 0x24, "<name>_b" */
    NUHSPECIAL shadow_special;        /* 0x30, "<name>_shadow" */
    NUVEC *shadow_origin;             /* 0x3c */
    GIZFORCE_CONFIG *config;          /* 0x40 */
    NUVEC offset;                     /* 0x44, how far it was moved */
    NUVEC size;                       /* 0x50 */
    float time_left;                  /* 0x5c */
    struct GIZFORCEGROUP *group;      /* 0x60 */
    float hits_left;                  /* 0x64 */
    float use_range_squared;          /* 0x68 */
    NUVEC position;                   /* 0x6c */
    NUVEC minimum;                    /* 0x78 */
    NUVEC maximum;                    /* 0x84 */
    NUVEC screen_position;            /* 0x90 */
    struct GameObject_s *user;        /* 0x9c */
    struct gizforce_s *next_in_stack; /* 0xa0 */
    float unknown_a4;                 /* 0xa4 */
    float stack_height;               /* 0xa8, what is below it */
    NUHSPECIAL decal_special;         /* 0xac, "<name>_decal" */
    float decal_time;                 /* 0xb8 */
    i16 process_sfx;                  /* 0xbc, -1 without one */
    i16 complete_sfx;                 /* 0xbe */
    i16 return_sfx;                   /* 0xc0 */
    i16 blow_up_index;                /* 0xc2, in WORLDINFO.blownups */
    i16 turret_index;                 /* 0xc4 */
    unsigned char unknown_c6[2];
} GIZFORCE;

typedef struct GIZFORCEGROUP {
    GIZFORCE *forces[(0x340 - 0) / 4];
    int count;      /* 0x340 */
    NUVEC position; /* 0x344 */
} GIZFORCEGROUP;

struct GAMEANIMSET_s;

typedef struct GIZSPINNER_s {
    NUHSPECIAL special;             /* 0x00 */
    NUVEC position;                 /* 0x0c */
    struct GAMEANIMSET_s *anim_set; /* 0x18 */
    float unknown_1c;
    float speed;                 /* 0x20 */
    u16 rotation;                /* 0x24 */
    u16 target_rotation;         /* 0x26 */
    u16 start_rotation;          /* 0x28, when it was pushed */
    u16 reset_rotation;          /* 0x2a */
    u16 flags;                   /* 0x2c, SPINNER_ */
    unsigned char object_count;  /* 0x2e, in anim_set */
    signed char player;          /* 0x2f, who pushes it, -1 for nobody */
    unsigned char state;         /* 0x30, 0 at the start, 1 between, 2 at the end */
    unsigned char steps;         /* 0x31, to a whole turn */
    u16 paddle_offset;           /* 0x32, from the first paddle to the turn of the special */
    float timer;                 /* 0x34 */
    float target_radius;         /* 0x38, where the characters stand */
    float target_y_offset;       /* 0x3c */
    float collide_radius;        /* 0x40 */
    float floor_height;          /* 0x44 */
    struct obstacle_s *obstacle; /* 0x48, what it opens */
} GIZSPINNER;

typedef struct GAMEANIMSET_s {
    NULISTLNK link;
    float end_frame;
    u16 data_size;
    u8 max_objects;
    u8 num_objects;
    u8 num_animated;
    u16 playing : 1;
    u16 finished : 1;
    GAMEANIMOBJ *objects;
    void *data;
} GAMEANIMSET;

typedef struct obstacle_s {
    char name[0x10];                   /* 0x00 */
    NUVEC position;                    /* 0x10 */
    struct GAMEANIMSET_s *trigger_set; /* 0x1c, the objects of the obstacles that open it */
    struct GAMEANIMSET_s *anim_set;    /* 0x20 */
    int anim_state;                    /* 0x24, 2 at the end */
    struct GIZBUILDIT *buildit;        /* 0x28, what must be built first */
    NUGSPLINE *magnet_spline;          /* 0x2c */
    NUGSPLINE *camera_spline;          /* 0x30, the path of the camera while it opens */
    NUGSPLINE *lever;                  /* 0x34, two points when a character pulls it: the lever and where to stand from it */
    struct GameObject_s *opened_by;    /* 0x38 */

    union {                            /* 0x3c */
        struct obstacle_s *needed_for; /* the obstacle whose lever this one shows */
        float sock_position;           /* where in the sock of trigger_sock it opens */
    };

    float range_squared;        /* 0x40, how near a player must be */
    float camera_start;         /* 0x44 */
    float camera_end;           /* 0x48 */
    float camera_blend_in;      /* 0x4c */
    float camera_blend_out;     /* 0x50 */
    float door_close_timer;     /* 0x54 */
    float door_close_delay;     /* 0x58 */
    float chain_reverse_timer;  /* 0x5c, until it goes back to the phase before */
    float chain_reverse_time;   /* 0x60 */
    float shadow_y;             /* 0x64, the floor below the lever */
    unsigned int bits[2];       /* 0x68 */
    unsigned int flags;         /* 0x70, OBSTACLE_* */
    u16 size;                   /* 0x74, in bytes with its sets */
    unsigned char finish_type;  /* 0x76, what counts as finished: 0 and 2 the end, 1 any place on the way */
    unsigned char trigger_type; /* 0x77, what opens it: 1 it does so by itself, 2 a sock, 3 its range, 4 the ground, 5 other objects, 6 a
                                   lever, 7 chains, 8 a platform */

    struct {
        signed char chain;
        signed char phase;
    } trigger_chains[6]; /* 0x78 */

    signed char next_chain;       /* 0x84, -1 without one */
    signed char next_chain_phase; /* 0x85 */
    signed char terrain_type;     /* 0x86, the ground that opens it, -1 for none */
    signed char trigger_sock;     /* 0x87, -1 without one */
    signed char chain;            /* 0x88, -1 without one */
    signed char chain_phase;      /* 0x89 */
    signed char next_phase;       /* 0x8a, -1: the one after chain_phase */
    unsigned char invisible : 1;
    unsigned char locked : 1;
    unsigned char being_used : 1;
    unsigned char disabled : 1;
    unsigned char unknown_8b_4 : 1;
    unsigned char has_spinner : 1;
    unsigned char unknown_8b_6 : 1;
    unsigned char has_free_play_objects : 1; /* objects that free play hides */
    float activation_time;                   /* 0x8c */
    float shake_timer;                       /* 0x90, the lever shakes */
    unsigned char machine;                   /* 0x94, 0 hats, 5 helmets, 6 bounties */
    unsigned char helmet;                    /* 0x95, the kind of helmet that its panel asks for */
    unsigned char previous_helmet;           /* 0x96 */
    unsigned char level_pickup; /* 0x97, what the level does with the next phase, or 0x20 and the pickup of the level without which the
                                   camera shows it */
} OBSTACLE;

typedef struct zipup_s {
    NUGSPLINE *path;         /* 0x00, where to stand, the hook, where to land */
    GIZFORCE *force;         /* 0x04, only there once it is complete */
    NUHSPECIAL special;      /* 0x08, only there while it shows or once its animation is over */
    unsigned char active;    /* 0x14 */
    signed char chain;       /* 0x15, of obstacles, -1 without one */
    signed char chain_phase; /* 0x16 */
    unsigned char unknown_17;
    NUVEC from_landing;            /* 0x18, the rope at the start of the swing */
    NUVEC rope;                    /* 0x24, as it hangs now */
    NUVEC *position;               /* 0x30 */
    struct GameObject_s *occupant; /* 0x34 */
    u16 swing_angle;               /* 0x38 */

    union { /* 0x3a */
        unsigned char flags;

        struct {
            unsigned char swing : 1;
            unsigned char in_use : 1;
            unsigned char flags_2 : 1;
            unsigned char no_draw : 1;
        };
    };

    unsigned char hack; /* 0x3b */
} ZIPUP;

typedef struct CABLE_s {
    GAMEOBJECT *source;        /* 0x000 */
    GAMEOBJECT *target;        /* 0x004 */
    NUVEC points[16];          /* 0x008 */
    NUVEC velocities[16];      /* 0x0c8 */
    float segment_lengths[15]; /* 0x188 */
    float max_length;          /* 0x1c4 */
    float total_length;        /* 0x1c8 */
    unsigned char unknown_1cc[4];
    float slack;                    /* 0x1d0 */
    float pull_time;                /* 0x1d4 */
    unsigned char wrap_indices[15]; /* 0x1d8 */
    unsigned char point_count;      /* 0x1e7 */
    unsigned char wrap_count;       /* 0x1e8 */
    u16 active : 1;                 /* 0x1ea */
    u16 can_detach : 1;             /* the special button of the source releases the cable */
    u16 released : 1;               /* let go: it falls to the ground and is destroyed there */
} CABLE;

extern "C" float alert_timer;
extern "C" GAMEOBJECT *player;

static int GameObjUsingForce(GAMEOBJECT *object, GIZFORCE *force) {
    if (object != NULL && object->player.gizforce_target != NULL && object->player.gizforce_target->being_used) {
        if (force == NULL) {
            return 1;
        }
        if (force->group != NULL) {
            int index;
            for (index = 0; index < force->group->count; ++index) {
                if (object->player.gizforce_target == force->group->forces[index]) {
                    return 1;
                }
            }
        } else if (object->player.gizforce_target == force) {
            return 1;
        }
    }
    return 0;
}

float FUN_005a8ed0(AISYS *system, AISCRIPTPROCESS *process, AIPACKET *packet, char *name, void *argument) {
    if (packet != NULL && packet->apiobj != NULL && GameObjUsingForce((GAMEOBJECT *)packet->apiobj->objptr, (GIZFORCE *)argument)) {
        return 1.0f;
    }
    return 0.0f;
}
