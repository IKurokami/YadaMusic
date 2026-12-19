// C++ effect modules. See licenses/JIZURA-MIT.txt.
#include "kinetic/values.h"
namespace pm::kinetic::expr {
void install_util(V);
void install_text(V);
void install_anim(V);
void install_layouts(V);
void install_decorBase(V);
void install_render(V);
void install_bgcamB(V);
void install_decor(V);
void install_decorB(V);
void install_enter(V);
void install_enterB(V);
void install_exit(V);
void install_exitB(V);
void install_fxB(V);
void install_horror1(V);
void install_horror2(V);
void install_horror3(V);
void install_kinetic1(V);
void install_kinetic2(V);
void install_kinetic3(V);
void install_layoutsA(V);
void install_layoutsB(V);
void install_layoutsC(V);
void install_layoutsD(V);
void install_looks(V);
void install_treattrans(V);
void install_typo1(V);
void install_typo2(V);
void install_typo3(V);
void install_x2_bg(V);
void install_x2_camtr(V);
void install_x2_decA(V);
void install_x2_decB(V);
void install_x2_decC(V);
void install_x2_entA(V);
void install_x2_entB(V);
void install_x2_entC(V);
void install_x2_exA(V);
void install_x2_exB(V);
void install_x2_exC(V);
void install_x2_fx(V);
void install_x2_hold(V);
void install_x2_horrorA(V);
void install_x2_horrorB(V);
void install_x2_kineticA(V);
void install_x2_kineticB(V);
void install_x2_layA(V);
void install_x2_layB(V);
void install_x2_layC(V);
void install_x2_layD(V);
void install_x2_treat(V);
void install_x2_typoA(V);
void install_x2_typoB(V);
void install_x2_waA(V);
void install_x2_waB(V);
namespace {
constexpr void (*modules[])(V){
    install_bgcamB,
    install_decor,
    install_decorB,
    install_enter,
    install_enterB,
    install_exit,
    install_exitB,
    install_fxB,
    install_horror1,
    install_horror2,
    install_horror3,
    install_kinetic1,
    install_kinetic2,
    install_kinetic3,
    install_layoutsA,
    install_layoutsB,
    install_layoutsC,
    install_layoutsD,
    install_looks,
    install_treattrans,
    install_typo1,
    install_typo2,
    install_typo3,
    install_x2_bg,
    install_x2_camtr,
    install_x2_decA,
    install_x2_decB,
    install_x2_decC,
    install_x2_entA,
    install_x2_entB,
    install_x2_entC,
    install_x2_exA,
    install_x2_exB,
    install_x2_exC,
    install_x2_fx,
    install_x2_hold,
    install_x2_horrorA,
    install_x2_horrorB,
    install_x2_kineticA,
    install_x2_kineticB,
    install_x2_layA,
    install_x2_layB,
    install_x2_layC,
    install_x2_layD,
    install_x2_treat,
    install_x2_typoA,
    install_x2_typoB,
    install_x2_waA,
    install_x2_waB,
};
static_assert(std::size(modules)<=64);
}
void registerModules(V root,uint64_t mask){
    installBase(root);
    install_util(root);
    install_text(root);
    install_anim(root);
    install_layouts(root);
    install_decorBase(root);
    install_render(root);
    for(unsigned i=0;i<std::size(modules);++i)if(mask&(1ull<<i)){
        root.at(L"module"_k)=i+1;
        modules[i](root);
    }
}
void registerPacks(V root){registerModules(root,~uint64_t{});}
}
