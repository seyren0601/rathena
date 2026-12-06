// Copyright (c) rAthena Dev Teams - Licensed under GNU GPL
// For more information, see LICENCE in the main folder

#include "quickdrawshot.hpp"

#include <config/core.hpp>

#include "map/map.hpp"
#include "map/skill.hpp"
#include "map/pc.hpp"
#include "map/status.hpp"

SkillQuickDrawShot::SkillQuickDrawShot() : SkillImpl(RL_QD_SHOT) {
}

void SkillQuickDrawShot::modifyDamageData(Damage& dmg, const block_list& src, const block_list& target, uint16 skill_lv) const {
#ifdef RENEWAL
	const map_session_data* sd = BL_CAST(BL_PC, &src);

	dmg.div_ = 1;

	if (sd != nullptr) {
		dmg.div_ += sd->status.job_level / 20;
	}
#else
	// [Rebellion] Fixed hit count (job level goes to 100 in pre-renewal):
	// manual follow-up (Lv1-4) 3 hits, automatic (max level) 2 hits
	dmg.div_ = (skill_lv >= QD_SHOT_AUTO_LEVEL) ? 2 : 3;
#endif
}

void SkillQuickDrawShot::calculateSkillRatio(const Damage* wd, const block_list* src, const block_list* target, uint16 skill_lv, int32& base_skillratio, int32 mflag) const {
#ifndef RENEWAL
	// [Rebellion] Per hit: Lv1-4 75% .. 150% (manual), max level 75% (automatic)
	if (skill_lv >= QD_SHOT_AUTO_LEVEL)
		base_skillratio += -100 + 75;
	else
		base_skillratio += -100 + 50 + 25 * skill_lv;
#endif
}

void SkillQuickDrawShot::castendNoDamageId(block_list* src, block_list* target, uint16 skill_lv, t_tick tick, int32& flag) const {
	// Remember main target as it will always be hit by this skill
	skill_area_temp[1] = target->id;
	// Iterate through all enemies in the area
	map_foreachinallrange(skill_area_sub, src, skill_get_splash(getSkillId(), skill_lv), BL_CHAR, src, getSkillId(), skill_lv, tick, flag | BCT_ENEMY | 1, skill_castend_damage_id);
	// End here to prevent spamming of the skill onto the target
	status_change_end(src, SC_QD_SHOT_READY);
	skill_area_temp[1] = 0;
}

void SkillQuickDrawShot::castendDamageId(block_list* src, block_list* target, uint16 skill_lv, t_tick tick, int32& flag) const {
	status_change* tsc = status_get_sc(target);

	// Except for main target, only units marked with crimson marker are valid targets
	if (skill_area_temp[1] == target->id || (tsc != nullptr && tsc->getSCE(SC_C_MARKER) != nullptr)) {
		skill_attack(skill_get_type(getSkillId()), src, src, target, getSkillId(), skill_lv, tick, flag);
	}
}
