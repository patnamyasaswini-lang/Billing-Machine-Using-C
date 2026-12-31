"""End-to-end checks of the compiled C program (Python standard library)."""
import subprocess
import sys
from pathlib import Path

binary = str(Path(sys.argv[1] if len(sys.argv) > 1 else "./billing_machine").resolve())


def run(lines):
    result = subprocess.run([binary], input=lines, text=True, capture_output=True, timeout=5, check=True)
    return result.stdout


def expect_total(output, subtotal, tax, total):
    for line in (f"Subtotal: {subtotal}", f"Tax (10%): {tax}",
                 f"Total bill (including 10% tax): {total}"):
        assert line in output, line


cases = []

# Same products/quantities as the supplied screenshot.
def screenshot_case():
    output = run("2\n2\n4\n2\n7\n2\n2\n13\n7\n3\n5\n")
    expect_total(output, "1340.00", "134.00", "1474.00")
    assert "Cart contents:" in output and "Final bill:" in output
    assert all(x in output for x in ("1Kg Watermelon", "75gm-InstantPasta", "80gm-Dry Fish"))


def empty():
    out = run("5\n")
    expect_total(out, "0.00", "0.00", "0.00")
    assert "(Cart is empty)" in out


def accumulated_quantity():
    out = run("2\n2\n1\n2\n2\n2\n5\n")
    expect_total(out, "300.00", "30.00", "330.00")


def removed_quantity():
    out = run("2\n2\n4\n4\n2\n1\n5\n")
    expect_total(out, "300.00", "30.00", "330.00")
    assert "Removed 1 x 1Kg Watermelon." in out


def invalid_input():
    out = run("a\n99\n2\n999\n2\n0\n-1\n2\n5\n")
    assert out.count("Invalid input.") >= 5
    expect_total(out, "200.00", "20.00", "220.00")


def tax_rounding():
    out = run("2\n9\n1\n5\n")
    expect_total(out, "25.55", "2.56", "28.11")


def quantity_limit_and_eof():
    out = run("2\n2\n10000\n9999\n2\n2\n5\n")
    assert "Maximum cart quantity reached" in out
    expect_total(out, "999900.00", "99990.00", "1099890.00")
    assert "Input closed. Exiting." in run("")
    assert "Exited without checkout." in run("0\n")


for test in (screenshot_case, empty, accumulated_quantity, removed_quantity,
             invalid_input, tax_rounding, quantity_limit_and_eof):
    test()
    print(f"PASS: {test.__name__}")
print("7/7 end-to-end tests passed.")
