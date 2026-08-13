from pathlib import Path
required = [
  'arduino_code/AntiTheftLocker/AntiTheftLocker.ino', 'simulation/wokwi/sketch.ino',
  'simulation/wokwi/diagram.json', 'dashboard/app.py', 'dashboard/templates/index.html',
  'circuit_diagram/wiring_table.md', 'outputs/test_results.csv', 'README.md'
]
root = Path(__file__).parent
missing = [p for p in required if not (root/p).exists()]
if missing:
    raise SystemExit('Missing: ' + ', '.join(missing))
print('Project structure validation: PASS')
