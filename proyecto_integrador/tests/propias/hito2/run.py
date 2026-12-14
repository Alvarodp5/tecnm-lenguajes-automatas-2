import json
import subprocess
from pathlib import Path

base = Path(__file__).resolve().parent
root = base.parent.parent.parent

casos = json.loads(
    (base / "casos.json").read_text()
)

correctas = 0

for caso in casos:
    resultado = subprocess.run(
        [
            str(root / "lenguajito"),
            str(base / caso["archivo"]),
            caso["modo"]
        ],
        capture_output=True,
        text=True,
        timeout=10
    )

    salida = (
        resultado.stdout + resultado.stderr
    ).strip()

    if caso["retorno"] == 0:
        valido = salida == caso["esperado"]
    else:
        valido = caso["esperado"] in salida

    if caso["archivo"] == "07_multiples.lj":
        valido = valido and salida.count("error S01:") == 2

    if caso["archivo"] == "08_limite.lj":
        valido = valido and salida.count("error S01:") == 20

    valido = valido and (
        resultado.returncode == caso["retorno"]
    )

    if valido:
        correctas += 1

    estado = "OK" if valido else "FALLO"
    print(f"[{estado}] {caso['archivo']}")

    if not valido:
        print(salida)

print(f"\nPruebas propias Hito 2: {correctas}/{len(casos)}")

raise SystemExit(0 if correctas == len(casos) else 1)
