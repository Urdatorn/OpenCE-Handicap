"""The real network_coop_bsp_switch_needed of network_coop.c: how many players in a co-op loading zone load the
level's next part on a dedicated server, with server.coop_bsp_switch "majority" and "half"."""

import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from harness import CHECK_FAILED, build, function, mutated, read, run  # noqa: E402

CASES = ["majority", "half"]

# a fault in network_coop_bsp_switch_needed and the case that must catch it
NEGATIVE_CONTROLS = {
    "half-rounds-down": (("(total + 1) / 2", "total / 2"), "half"),
    "majority-is-half": (("return total / 2 + 1;", "return (total + 1) / 2;"), "majority"),
    "half-ignored": (('"half") == 0', '"none") == 0'), "half"),
    "half-of-none-is-none": (("total > 0 ? (total + 1) / 2 : 1", "(total + 1) / 2"), "half"),
}


def generated(fault=None):
    code = function(read("port/linux/game/network_coop.c"), "network_coop_bsp_switch_needed")
    if fault:
        code = mutated(code, *fault)
    return (("under_test.inc", code + "\n"),)


@pytest.mark.parametrize("case", CASES)
def test_case(case):
    status, output = run(build("coop_bsp_switch_needed", generated()), case)
    assert status == 0, output


@pytest.mark.parametrize("control", NEGATIVE_CONTROLS)
def test_negative_control(control):
    fault, case = NEGATIVE_CONTROLS[control]
    status, output = run(build("coop_bsp_switch_needed", generated(fault)), case)
    assert status == CHECK_FAILED, f"network_coop.c with a fault ({control}) passed '{case}': the test cannot see it"
