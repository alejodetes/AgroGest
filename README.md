# AgroGest
🌱 AgroGest - Sistema de Gestión Agrícola

AgroGest es una pequeña aplicación Flask que expone un API para gestionar parcelas agrícolas y un `frontend.html` estático que consume dicho servicio. El backend persiste la información en el archivo `Agro_Gest/Agrogest_py/parcelas.csv`, por lo que no necesitas una base de datos adicional.

## Requisitos previos

- Python 3.10+ instalado
- `pip` actualizado
- Opcional pero recomendado: un entorno virtual (venv)

## Instalación de dependencias

Clona el repositorio y, desde la raíz del proyecto, ejecuta los siguientes pasos:

### Linux / macOS

```bash
python3 -m venv venv
source venv/bin/activate
pip install --upgrade pip
pip install -r requirements.txt
```

### Windows (PowerShell)

```powershell
python -m venv venv
.\venv\Scripts\Activate.ps1
python -m pip install --upgrade pip
pip install -r requirements.txt
```

## Ejecución del servidor

1. Asegúrate de que el entorno virtual esté activado.
2. Sitúate en `Agro_Gest/Agrogest_py`.
3. Ejecuta el servidor Flask.

### Linux / macOS

```bash
cd Agro_Gest/Agrogest_py
python3 server.py
```

### Windows (PowerShell)

```powershell
Set-Location Agro_Gest/Agrogest_py
python server.py
```

El servidor se levanta en `http://127.0.0.1:8080`. Para interactuar con la interfaz, abre `Agro_Gest/Agrogest_py/frontend.html` en tu navegador (puedes usar `code`, `xdg-open`, `start`, etc.).

## Archivos relevantes

- `requirements.txt`: dependencias del backend (`Flask`, `flask-cors`).
- `Agro_Gest/Agrogest_py/server.py`: API REST principal.
- `Agro_Gest/Agrogest_py/frontend.html`: cliente sencillo para probar el backend.
- `Agro_Gest/Agrogest_py/parcelas.csv`: almacena los registros; se crea automáticamente si no existe.

## Uso del API

| Método | Ruta | Descripción |
| ------ | ---- | ----------- |
| `GET` | `/parcelas` | Obtiene todas las parcelas guardadas. |
| `POST` | `/parcelas` | Crea una nueva parcela (`nombre`, `semilla`, `fecha`). |
| `PUT` | `/parcelas/<id>` | Actualiza una parcela existente. |
| `DELETE` | `/parcelas/<id>` | Elimina la parcela indicada. |

### Ejemplos rápidos

#### Linux / macOS

```bash
curl -X GET http://127.0.0.1:8080/parcelas

curl -X POST http://127.0.0.1:8080/parcelas \
  -H "Content-Type: application/json" \
  -d '{"nombre":"Parcela Norte","semilla":"Maíz","fecha":"2024-05-01"}'

curl -X PUT http://127.0.0.1:8080/parcelas/1 \
  -H "Content-Type: application/json" \
  -d '{"semilla":"Trigo"}'

curl -X DELETE http://127.0.0.1:8080/parcelas/1
```

#### Windows (PowerShell)

```powershell
curl.exe -X GET "http://127.0.0.1:8080/parcelas"

curl.exe -X POST "http://127.0.0.1:8080/parcelas" ^
  -H "Content-Type: application/json" ^
  -d "{\"nombre\":\"Parcela Norte\",\"semilla\":\"Maíz\",\"fecha\":\"2024-05-01\"}"

curl.exe -X PUT "http://127.0.0.1:8080/parcelas/1" ^
  -H "Content-Type: application/json" ^
  -d "{\"semilla\":\"Trigo\"}"

curl.exe -X DELETE "http://127.0.0.1:8080/parcelas/1"
```

## Gestión de datos

- Los registros se almacenan en `Agro_Gest/Agrogest_py/parcelas.csv`.
- Puedes precargar datos editando el CSV (formato: `id,nombre,semilla,fecha`).
- Si el archivo se corrompe, bórralo (con el servidor detenido) y Flask lo recreará en el siguiente arranque.

## Detener el servicio

Presiona `Ctrl+C` en la terminal donde corre Flask para apagar el servidor. Recuerda desactivar el entorno virtual cuando termines (`deactivate` tanto en Linux/macOS como en Windows).
