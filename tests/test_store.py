"""Exercise the section-based C-Store checkout via standard input."""
import subprocess
import sys


def run(data, success=True):
    p = subprocess.run([sys.argv[1]], input=data, text=True, capture_output=True, timeout=5)
    assert p.returncode == (0 if success else 1), p
    return p.stdout.split("Bill:\n")[-1]


receipt = run("2\n3\n4\ny\n7\n8\n2\ny\n13\n6\n7\nn\n")
assert "Subtotal: 1340.00\nTax (10%): 134.00\nTotal bill (including 10% tax): 1474.00" in receipt
for product in ["1Kg Watermelon", "75gm-InstantPasta", "80gm-Dry Fish"]:
    assert receipt.count(product) == 1
print("PASS: C-Store sample receipt")

# Test the last entry in every section and reject the first invalid index.
last_items = [(8, 35), (8, 60), (8, 2000), (10, 300), (10, 80), (10, 80),
              (10, 100), (8, 160), (11, 120), (11, 80), (11, 180), (10, 30), (8, 120)]
for section, (index, price) in enumerate(last_items, 1):
    result = run(f"{section}\n{index}\n1\nn\n")
    assert f"Subtotal: {price}.00\n" in result
    run(f"{section}\n{index + 1}\n", False)
print("PASS: all 13 sections and their item limits")

result = run("2\n3\n1\nY\n2\n3\n2\nn\n")
assert result.count("1Kg Watermelon") == 1 and "Subtotal: 300.00\n" in result
for data in ["", "14\n", "x\n", "2\n3\n-5\n", "2\n3\n0\n", "2\n3\n9999\ny\n2\n3\n1\n"]:
    run(data, False)
print("PASS: repeated items, invalid input and quantity limits")
