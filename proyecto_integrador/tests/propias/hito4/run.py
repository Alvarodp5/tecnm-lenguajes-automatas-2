from pathlib import Path
import subprocess
import tempfile

raiz = Path(__file__).resolve().parent
binario = raiz.parent.parent.parent / "lenguajito"

casos = {
    "01_plegado.lj": "10\n30\n",
    "02_codigo_muerto.lj": "0\n",
    "03_temporales.lj": "12\n32\n",
    "04_ambitos.lj": "25\n15\n",
    "05_control.lj": "1\n100\n3\n",
    "06_aritmetica.lj": "24\n16\n80\n5\n",
    "07_identificadores.lj": "21\n"
}

correctos = 0

for nombre, esperado in casos.items():
    try:
        fuente = raiz / nombre

        r = subprocess.run(
            [str(binario), str(fuente), "--run"],
            capture_output=True, text=True,
            timeout=15, check=True
        )

        assert r.stdout == esperado

        with tempfile.TemporaryDirectory() as tmp:
            carpeta = Path(tmp)
            asm = carpeta / "programa.s"
            obj = carpeta / "programa.o"
            exe = carpeta / "programa"

            r = subprocess.run(
                [str(binario), str(fuente), "--asm"],
                capture_output=True, text=True,
                timeout=15, check=True
            )

            asm.write_text(r.stdout)

            subprocess.run(
                ["as", "--64", str(asm), "-o", str(obj)],
                check=True, timeout=15
            )

            subprocess.run(
                ["gcc", str(obj), "-o", str(exe)],
                check=True, timeout=15
            )

            assert exe.read_bytes()[:4] == b"\x7fELF"

            r = subprocess.run(
                [str(exe)], capture_output=True,
                text=True, timeout=15, check=True
            )

            assert r.stdout == esperado

        print("OK:", nombre)
        correctos += 1

    except Exception as e:
        print("ERROR:", nombre, e)

print(f"Pruebas propias Hito 4: {correctos}/{len(casos)}")

raise SystemExit(0 if correctos == len(casos) else 1)
