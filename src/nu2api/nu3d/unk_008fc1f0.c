// from lsw2 nu2api/nu3d/nudlist.c

#include "../../nu2api/nucore/common.h"
typedef struct nuclipobject_s NUCLIPOBJECT;
typedef struct nudisplaylistrenderscene_s NUDISPLAYLISTRENDERSCENE;
typedef struct nufrustrum_s NUFRUSTRUM;
typedef struct nugobj_s NUGOBJ;
typedef struct nugspline_s NUGSPLINE;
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

typedef struct nudisplaylist_s {
    NUDISPLAYSCENE *dlist;
    int mtl_id;
    NURNDRSTATE *state;
    NUDISPLAYLISTITEM *mtl_item;
    NUDISPLAYLISTITEM *first;
    NUDISPLAYLISTITEM *mtl_last;
    NUDISPLAYLISTITEM *dyn_geom;
    unsigned int texture_slots;
    int can_be_updated : 1;
    int pad : 31;
    NUDISPLAYLISTITEM *add_item;
    NUDISPLAYLISTITEM *scene_first[2];
    NUDISPLAYLISTITEM *scene_next;
    int scene_buffer;
    int nscene_items;
    int expansion_5;
    int expansion_6;
} NUDISPLAYLIST;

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

typedef struct numtlanimset_s {
    NUDISPLAYSCENE *scene;
    int nmtls;
    int *mtls;
    struct numtlanimset_s *next;
} NUMTLANIMSET;

typedef struct nudisplaylistmanager_s {
    int ndisplay_lists;
    NUDISPLAYSCENE *dlists[256];
    NUDISPLAYSCENE dyn_mtl_dlist;
    int nnew_materials;
    NUMTL **new_materials;
    int ndel_materials;
    NUMTL **del_materials;
    unsigned char *material_used;
    NUMTL *temp_mtl;
    VARIPTR mtlbuff;
    VARIPTR mtlbuffend;
    unsigned char *mtl_buffers_used;
    NUDISPLAYLIST dlist_2d;
    NUDISPLAYLISTITEM dlist_2d_first;
    NUDISPLAYLIST *current_dlist;
    int nsort_pris;
    NUSORTPRI *sort_list;
    NUDISPLAYLISTRENDERSCENE *render_scenes[8];
    int nrender_scenes;
    int maxfx;
    char *fx_used;
    NUSORTPRI *fx_sort_pris;
    NUDISPLAYLISTITEM *fx_items;
    int loading_critical_section;
    NUMTLANIMSET *mtlanim_list;
} NUDISPLAYLISTMANAGER;

extern NUDISPLAYLISTMANAGER global_dlist_manager;
extern unsigned char PortalVisiFlags[625];

int NuDisplaySceneIsLoaded(NUDISPLAYSCENE *ds) {
    int i;

    for (i = 0; i < global_dlist_manager.ndisplay_lists; i++) {
        if (global_dlist_manager.dlists[i] == ds) {
            return 1;
        }
    }
    return 0;
}
