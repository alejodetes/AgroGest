from flask import Flask, request, jsonify
from flask_cors import CORS
import csv
import os

app = Flask(__name__)
CORS(app)

RUTA_CSV = 'parcelas.csv'

def cargar_parcelas():
    parcelas = []
    if not os.path.exists(RUTA_CSV):
        return parcelas, 1
    
    try:
        with open(RUTA_CSV, 'r', encoding='utf-8') as f:
            reader = csv.reader(f)
            max_id = 0
            for row in reader:
                if len(row) >= 4:
                    try:
                        id_parcela = int(row[0])
                        nombre = row[1]
                        semilla = row[2]
                        fecha = row[3]
                        parcelas.append({
                            'id': id_parcela,
                            'nombre': nombre,
                            'semilla': semilla,
                            'fecha': fecha
                        })
                        max_id = max(max_id, id_parcela)
                    except ValueError:
                        continue
    except Exception as e:
        print(f"Error cargando CSV: {e}")
    
    next_id = max_id + 1 if parcelas else 1
    return parcelas, next_id

def guardar_parcelas(parcelas):
    try:
        with open(RUTA_CSV, 'w', newline='', encoding='utf-8') as f:
            writer = csv.writer(f)
            for parcela in parcelas:
                writer.writerow([
                    parcela['id'],
                    parcela['nombre'],
                    parcela['semilla'],
                    parcela['fecha']
                ])
        return True
    except Exception as e:
        print(f"Error guardando CSV: {e}")
        return False

def to_title_case(texto):
    if texto:
        return texto.title().strip()
    return texto

@app.route('/parcelas', methods=['GET'])
def obtener_parcelas():
    parcelas, _ = cargar_parcelas()
    return jsonify(parcelas)

@app.route('/parcelas', methods=['POST'])
def crear_parcela():
    try:
        parcelas, next_id = cargar_parcelas()
        
        data = request.get_json()
        if not data:
            return jsonify({'error': 'Datos JSON requeridos'}), 400
        
        # Validar campos requeridos
        if not data.get('nombre') or not data.get('semilla') or not data.get('fecha'):
            return jsonify({'error': 'Nombre, semilla y fecha son requeridos'}), 400
        
        nueva_parcela = {
            'id': next_id,
            'nombre': to_title_case(data.get('nombre', '')),
            'semilla': to_title_case(data.get('semilla', '')),
            'fecha': data.get('fecha', '')
        }
        
        parcelas.append(nueva_parcela)
        if guardar_parcelas(parcelas):
            return jsonify({'ok': True, 'id': next_id})
        else:
            return jsonify({'error': 'Error al guardar'}), 500
            
    except Exception as e:
        return jsonify({'error': str(e)}), 500

@app.route('/parcelas/<int:id_parcela>', methods=['PUT'])
def actualizar_parcela(id_parcela):
    try:
        parcelas, _ = cargar_parcelas()
        
        data = request.get_json()
        if not data:
            return jsonify({'error': 'Datos JSON requeridos'}), 400
        
        for parcela in parcelas:
            if parcela['id'] == id_parcela:
                if 'nombre' in data and data['nombre']:
                    parcela['nombre'] = to_title_case(data['nombre'])
                if 'semilla' in data and data['semilla']:
                    parcela['semilla'] = to_title_case(data['semilla'])
                if 'fecha' in data and data['fecha']:
                    parcela['fecha'] = data['fecha']
                
                if guardar_parcelas(parcelas):
                    return jsonify({'ok': True})
                else:
                    return jsonify({'error': 'Error al guardar'}), 500
        
        return jsonify({'error': 'no encontrado'}), 404
    except Exception as e:
        return jsonify({'error': str(e)}), 500

@app.route('/parcelas/<int:id_parcela>', methods=['DELETE'])
def eliminar_parcela(id_parcela):
    try:
        parcelas, _ = cargar_parcelas()
        
        nuevas_parcelas = [p for p in parcelas if p['id'] != id_parcela]
        
        if len(nuevas_parcelas) == len(parcelas):
            return jsonify({'error': 'no encontrado'}), 404
        
        if guardar_parcelas(nuevas_parcelas):
            return jsonify({'ok': True})
        else:
            return jsonify({'error': 'Error al guardar'}), 500
    except Exception as e:
        return jsonify({'error': str(e)}), 500

@app.route('/')
def index():
    return "Servidor AgroGest funcionando correctamente!"

if __name__ == '__main__':
    print("=== SERVICOR AGROGEST FLASK INICIADO ===")
    print("URL: http://127.0.0.1:8080")
    print("Frontend: Abre frontend.html en tu navegador")
    print("Presiona Ctrl+C para detener el servidor")
    app.run(host='127.0.0.1', port=8080, debug=True)