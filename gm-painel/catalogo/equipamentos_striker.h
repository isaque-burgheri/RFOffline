// Generated read-only by gerar_equipamentos_striker.py.
#pragma once
namespace rf_striker {
struct Gear { const char *code, *label, *name, *english, *note; int group, armorSet, level, quantity; };
inline constexpr const char* kArmorSets[] = {
    "Ancient Launcher — Didalos Tactical, nível 50",
    "Archon Launcher — Empire Executor, nível 50",
    "Intense Launcher — tipo B, nível 55",
    "Strength Intense Launcher — tipo C, nível 55",
};
inline constexpr Gear kGear[] = {
    {"ihafc50", "Capacete", "Capacete Vingador", "Didalos Tactical Head<L-type>", "Peça Launcher/Accretia. Bônus completos do conjunto não calculados pelo painel.", 0, 0, 50, 1},
    {"iuafc50", "Peitoral", "Núcleo Vingador", "Didalos Tactical Core<L-type>", "Peça Launcher/Accretia. Bônus completos do conjunto não calculados pelo painel.", 0, 0, 50, 1},
    {"ilafc50", "Calça", "Pernas Vingadoras", "Didalos Tactical Leg<L-type>", "Peça Launcher/Accretia. Bônus completos do conjunto não calculados pelo painel.", 0, 0, 50, 1},
    {"igafc50", "Luvas", "Braços Vingadores", "Didalos Tactical Arm<L-type>(", "Peça Launcher/Accretia. Bônus completos do conjunto não calculados pelo painel.", 0, 0, 50, 1},
    {"isafc50", "Botas", "Pés Vingadores", "Didalos Tactical Landing<L-type>", "Peça Launcher/Accretia. Bônus completos do conjunto não calculados pelo painel.", 0, 0, 50, 1},
    {"ihacf50", "Capacete", "Cabeça de Executor do Império", "Empire's Executor Head(AccretiaLauncherD)", "Peça Launcher/Accretia. Bônus completos do conjunto não calculados pelo painel.", 0, 1, 50, 1},
    {"iuacf50", "Peitoral", "Núcleo de Executor do Império", "Empire's Executor Core(AccretiaLauncherD)", "Peça Launcher/Accretia. Bônus completos do conjunto não calculados pelo painel.", 0, 1, 50, 1},
    {"ilacf50", "Calça", "Pernas de Executor do Império", "Empire's Executor Leg(AccretiaLauncherD)", "Peça Launcher/Accretia. Bônus completos do conjunto não calculados pelo painel.", 0, 1, 50, 1},
    {"igacf50", "Luvas", "Braçadeira de Executor do Império", "Empire's Executor Arm(AccretiaLauncherD)", "Peça Launcher/Accretia. Bônus completos do conjunto não calculados pelo painel.", 0, 1, 50, 1},
    {"isacf50", "Botas", "Landing de Executor do Império", "Empire's Executor Landing(AccretiaLauncherD)", "Peça Launcher/Accretia. Bônus completos do conjunto não calculados pelo painel.", 0, 1, 50, 1},
    {"ihafb55", "Capacete", "Capacete Lançador Negro Reforçado", "Intense Black Launcher Head(AccretiaLauncherB)", "Peça Launcher/Accretia. Bônus completos do conjunto não calculados pelo painel.", 0, 2, 55, 1},
    {"iuafb55", "Peitoral", "Núcleo Lançador Negro Reforçado", "Intense Black Launcher Core(AccretiaLauncherB)", "Peça Launcher/Accretia. Bônus completos do conjunto não calculados pelo painel.", 0, 2, 55, 1},
    {"ilafb55", "Calça", "Pernas Lançadoras Negras Reforçadas", "Intense Black Launcher Leg(AccretiaLauncherB)", "Peça Launcher/Accretia. Bônus completos do conjunto não calculados pelo painel.", 0, 2, 55, 1},
    {"igafb55", "Luvas", "Braçadeira Lançadora Negra Reforçada", "Intense Black Launcher Arm(AccretiaLauncherB)", "Peça Launcher/Accretia. Bônus completos do conjunto não calculados pelo painel.", 0, 2, 55, 1},
    {"isafb55", "Botas", "Landing Lançador Negro Reforçado", "Intense Black Launcher Landing(AccretiaLauncherB)", "Peça Launcher/Accretia. Bônus completos do conjunto não calculados pelo painel.", 0, 2, 55, 1},
    {"ihafu55", "Capacete", "Capacete Lançador Negro Fantasma", "Strength Intense Black Launcher Head(C)", "Peça Launcher/Accretia. Bônus completos do conjunto não calculados pelo painel.", 0, 3, 55, 1},
    {"iuafu55", "Peitoral", "Núcleo Lançador Negro Fantasma", "Strength Intense Black Launcher Core(C)", "Peça Launcher/Accretia. Bônus completos do conjunto não calculados pelo painel.", 0, 3, 55, 1},
    {"ilafu55", "Calça", "Pernas Lançadoras Negras Fantasmas", "Strength Intense Black Launcher Leg(C)", "Peça Launcher/Accretia. Bônus completos do conjunto não calculados pelo painel.", 0, 3, 55, 1},
    {"igafu55", "Luvas", "Braçadeira Lançadora Negra Fantasma", "Strength Intense Black Launcher Arm(C)", "Peça Launcher/Accretia. Bônus completos do conjunto não calculados pelo painel.", 0, 3, 55, 1},
    {"isafu55", "Botas", "Landing Lançador Negro Fantasma", "Strength Intense Black Launcher Landing(C)", "Peça Launcher/Accretia. Bônus completos do conjunto não calculados pelo painel.", 0, 3, 55, 1},
    {"iwlud04", "Cerberus — High", "Cérbero (Alto)", "Cerberus(High)", "Relic ativo de nível 45, conforme a base; não é iwlub55. Munição do tipo I.", 1, -1, 45, 1},
    {"iwlud05", "Cerberus — Selado", "Cérbero Selada (Baixo)", "Sealed Cerberus(Low)", "Variante selada de nível 50. Não se promete o mesmo desempenho da versão High.", 1, -1, 50, 1},
    {"iwlxf55", "Leon — Launcher tipo C (3)", "Lança-chamas sombrio de Leon (Classe 3 C)", "Dark Flame Launcher of Leon(3 C Class)", "Launcher de nível 55. Munição do tipo K; compatível com foguetes IK.", 1, -1, 55, 1},
    {"iwlub55", "Intense Dark Flame — lança-chamas", "Lançador Estruturado Negro Reforçado(B)", "Intense Dark Flame Launcher(B)", "Lança-chamas de nível 55, não Cerberus. Usa combustível J; não foguetes IK.", 1, -1, 55, 1},
    {"sklu003", "Siege Launcher — ataque", "Sist. Lançamento de Ataque Épico(Launcher)", "Attack Epochal Siege Kit(Launcher)", "Launcher, nível 50.", 2, -1, 50, 1},
    {"sklu004", "Siege Launcher — defesa", "Sist. Lançamento de Defesa Épico(Launcher)", "Defence Epochal Siege Kit(Launcher)", "Launcher, nível 50.", 2, -1, 50, 1},
    {"sklu005", "Siege Launcher — Sniper Lecas", "Sistema de Lançamento Legado(Lança-Foguetes)", "Sniper Lecas Siege Kit(LauncherUse)", "Launcher, nível 55. Na base, sklu006 é nível 60.", 2, -1, 55, 1},
    {"sklu013", "Siege Flame — ataque", "Sist. Lançador de Ataque Épico(Launcher)", "Attack Epochal ThrowerSiege Kit(Launcher)", "Variante Thrower, nível 50. Confira o encaixe com a arma.", 2, -1, 50, 1},
    {"sklu014", "Siege Flame — defesa", "Sist. Lançador de Defesa Épico(Launcher)", "Defence Epochal ThrowerSiege Kit(Launcher)", "Variante Thrower, nível 50. Confira o encaixe com a arma.", 2, -1, 50, 1},
    {"sklu015", "Siege Flame — Fire Lecas", "Sistema de Lançamento Legado(Lança-Chamas)", "Fire Lecas Siege Kit(FlameUse)", "FlameUse, nível 55.", 2, -1, 55, 1},
    {"ibfir40", "Foguete Tera Nuclear", "TeraFoguete Nuclear", "Tera Nuclear Rocket", "Tipo IK: para Cerberus I e Leon C K.", 3, -1, 1, 99},
    {"ibfir41", "Foguete Tera Elétrico", "TeraFoguete de Eletricidade", "Tera Electric Rocket", "Tipo IK: para Cerberus I e Leon C K.", 3, -1, 1, 99},
    {"ibfir47", "Combustível Tera", "TeraCombustível Líquido", "Tera Liquid Fuel", "Tipo J: para Intense Dark Flame Launcher; não para Leon C.", 3, -1, 1, 99},
    {"ibfir71", "Combustível Tera de Gelo", "Tera combustível líquido gélido", "Tera Ice Liquid Fuel", "Tipo J: para Intense Dark Flame Launcher; não para Leon C.", 3, -1, 1, 99},
    {"ikaa006", "Jetpack Accretia — nível 50", "JetPack Pligel Avançados(AccretiaCape6)", "Advanced Panzer Jets(AccretiaCape6)", "Panzer Jets de Accretia. O código ikbb006 da lista é de Bellato.", 4, -1, 50, 1},
    {"ikxxx01", "Capa de GM — CEO Mantle", "Manto do Chefe", "CEO Mantle", "Opção de GM, não equipamento normal. Efeitos finais dependem do servidor.", 4, -1, 1, 1},
};
inline constexpr int kGearCount=sizeof(kGear)/sizeof(kGear[0]);
inline constexpr int kArmorSetCount=sizeof(kArmorSets)/sizeof(kArmorSets[0]);
}
