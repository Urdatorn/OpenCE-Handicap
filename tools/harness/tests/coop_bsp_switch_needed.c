/*
COOP_BSP_SWITCH_NEEDED.C (test)

The real network_coop_bsp_switch_needed of port/linux/game/network_coop.c:
how many players must stand in a co-op loading zone for a dedicated server
to load the level's next part, by server.coop_bsp_switch.
*/

#include "harness.h"

static char const *setting = "majority";

static char const *config_string(char const *name)
{
	(void)name;
	return setting;
}

#include "under_test.inc"

int main(int argc, char **argv)
{
	char const *case_name = argc > 1 ? argv[1] : "";

	/* more than half: three of four, two of three, one of one */
	CASE("majority")
	{
		setting = "majority";
		CHECK(network_coop_bsp_switch_needed(4) == 3, "%ld of 4, not 3", network_coop_bsp_switch_needed(4));
		CHECK(network_coop_bsp_switch_needed(3) == 2, "%ld of 3, not 2", network_coop_bsp_switch_needed(3));
		CHECK(network_coop_bsp_switch_needed(1) == 1, "%ld of 1, not 1", network_coop_bsp_switch_needed(1));
		return 0;
	}
	/* half: two of four, two of three, one of two, one of one, never none */
	CASE("half")
	{
		setting = "half";
		CHECK(network_coop_bsp_switch_needed(4) == 2, "%ld of 4, not 2", network_coop_bsp_switch_needed(4));
		CHECK(network_coop_bsp_switch_needed(3) == 2, "%ld of 3, not 2", network_coop_bsp_switch_needed(3));
		CHECK(network_coop_bsp_switch_needed(2) == 1, "%ld of 2, not 1", network_coop_bsp_switch_needed(2));
		CHECK(network_coop_bsp_switch_needed(1) == 1, "%ld of 1, not 1", network_coop_bsp_switch_needed(1));
		CHECK(network_coop_bsp_switch_needed(0) == 1, "%ld of 0, not 1", network_coop_bsp_switch_needed(0));
		return 0;
	}
	return 2;
}
