// ASB6 only (AEGIS_ASB6_LOGIC): the cases of the monster skills that are new in ASB6, included in the switch of
// CNPC::OnUseSkill's dispatcher (NPCSkillAttack.cpp; ASB6 0x4ffff9-0x5003ee).
	case SKID_NPC_MILLENNIUMSHIELD: AEGIS_NPCSKILL(this, MILLENNIUMSHIELD); break;
	case SKID_NPC_PULSESTRIKE2: AEGIS_NPCSKILL(this, PULSESTRIKE2); break;
	case SKID_NPC_MAXPAIN: AEGIS_NPCSKILL(this, MAXPAIN, data->data5); break;
	case SKID_NPC_MAXPAIN_ATK: AEGIS_NPCSKILL(this, MAXPAIN_ATK, data->data1); break;
	case SKID_NPC_HELLBURNING: AEGIS_NPCSKILL(this, HELLBURNING, data->data3); break;
	case SKID_NPC_JACKFROST: AEGIS_NPCSKILL(this, JACKFROST, data->data5); break;
	case SKID_NPC_WIDEWEB: AEGIS_NPCSKILL(this, WIDEWEB, data->data5); break;
	case SKID_NPC_WIDESUCK: WIDESUCK(data->data5); break;
	case SKID_NPC_FIRESTORM: AEGIS_NPCSKILL(this, FIRESTORM, data->data5); break;
	case SKID_NPC_REVERBERATION: AEGIS_NPCSKILL(this, REVERBERATION, data->data5); break;
	case SKID_NPC_HALLUCINATIONWALK: HALLUCINATIONWALK(data->data5); break;
	case SKID_NPC_ELECTRICWALK:
	case SKID_NPC_FIREWALK:
		PropertyWalk(SKID, data->data5);
		break;
	case SKID_NPC_DAMAGE_HEAL: DAMAGE_HEAL(data->data5); break;
	case SKID_NPC_IMMUNE_PROPERTY: IMMUNE_PROPERTY(data->data5); break;
	case SKID_NPC_WIDEBLEEDING2: WIDEBLEEDING2(data->data5); break;
	case SKID_NPC_WIDESILENCE2: WIDESILENCE2(data->data5); break;
	case SKID_NPC_WIDESTUN2: WIDESTUN2(data->data5); break;
	case SKID_NPC_WIDESTONE2: WIDESTONE2(data->data5); break;
	case SKID_NPC_WIDESLEEP2: WIDESLEEP2(data->data5); break;
	case SKID_NPC_WIDECURSE2: WIDECURSE2(data->data5); break;
	case SKID_NPC_WIDECONFUSE2: WIDECONFUSE2(data->data5); break;
	case SKID_NPC_WIDEFREEZE2: WIDEFREEZE2(data->data5); break;
	case SKID_NPC_HELLJUDGEMENT2: HELLJUDGEMENT2(data->data5); break;
