// Copyright (c) rAthena Dev Teams - Licensed under GNU GPL
// For more information, see LICENCE in the main folder

#include "massspiral.hpp"

#include <algorithm>

#include <common/random.hpp>

#include "map/status.hpp"

SkillMassSpiral::SkillMassSpiral() : WeaponSkillImpl(RL_MASS_SPIRAL) {
}

void SkillMassSpiral::calculateSkillRatio(const Damage* wd, const block_list* src, const block_list* target, uint16 skill_lv, int32& skillratio, int32 mflag) const {
#ifdef RENEWAL
	skillratio += -100 + 200 * skill_lv;
#else
	// [Rebellion] Pre-renewal scale: 220% .. 500%
	skillratio += -100 + 150 + 70 * skill_lv;
#endif
}

void SkillMassSpiral::applyAdditionalEffects(block_list* src, block_list* target, uint16 skill_lv, t_tick tick, int32 attack_type, enum damage_lv dmg_lv) const {
#ifdef RENEWAL
	sc_start2(src, target, SC_BLEEDING, 30 + 10 * skill_lv, skill_lv, src->id, skill_get_time(getSkillId(), skill_lv));
#else
	// [Rebellion] The bleed also works on bosses, and each tick (10 seconds) deals (50 + 30 * Lv)% of the shooter's ATK.
	// The damage per tick is stored in val3 and read by the SC_BLEEDING timer.
	const status_data* sstatus = status_get_status_data(*src);
	const status_data* tstatus = status_get_status_data(*target);
	int64 atk = static_cast<int64>(sstatus->batk) + sstatus->rhw.atk;
	int32 tick_damage = static_cast<int32>(std::max<int64>(1, atk * (50 + 30 * skill_lv) / 100));
	int32 chance = 30 + 10 * skill_lv;

	if (tstatus->mode & MD_STATUSIMMUNE) {
		// Bosses ignore the normal resistance check, so roll the chance here and force the status
		if (rnd() % 100 < chance)
			status_change_start(src, target, SC_BLEEDING, 10000, skill_lv, src->id, tick_damage, 0, skill_get_time(getSkillId(), skill_lv), SCSTART_NOAVOID);
	} else {
		status_change_start(src, target, SC_BLEEDING, 100 * chance, skill_lv, src->id, tick_damage, 0, skill_get_time(getSkillId(), skill_lv), SCSTART_NONE);
	}
#endif
}
