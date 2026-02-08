String getHTML() {
  String html = R"=====(
<!DOCTYPE html>
<html lang="ru">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Управление массажёром</title>
    <style>
        * {
            margin: 0;
            padding: 0;
            box-sizing: border-box;
        }
        
        body {
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            min-height: 100vh;
            display: flex;
            justify-content: center;
            align-items: center;
            padding: 20px;
        }
        
        .container {
            background: white;
            border-radius: 20px;
            padding: 30px;
            max-width: 500px;
            width: 100%;
            box-shadow: 0 20px 60px rgba(0,0,0,0.3);
        }
        
        h1 {
            text-align: center;
            color: #667eea;
            margin-bottom: 30px;
            font-size: 28px;
        }
        
        .form-group {
            margin-bottom: 20px;
        }
        
        label {
            display: block;
            margin-bottom: 8px;
            color: #333;
            font-weight: 600;
            font-size: 14px;
        }
        
        input[type="number"] {
            width: 100%;
            padding: 12px;
            border: 2px solid #e0e0e0;
            border-radius: 10px;
            font-size: 16px;
            transition: border-color 0.3s;
        }
        
        input[type="number"]:focus {
            outline: none;
            border-color: #667eea;
        }
        
        .error-message {
            color: #e74c3c;
            font-size: 12px;
            margin-top: 5px;
            display: none;
        }
        
        .slider-group {
            margin-bottom: 30px;
        }
        
        input[type="range"] {
            width: 100%;
            height: 8px;
            border-radius: 5px;
            background: #e0e0e0;
            outline: none;
            -webkit-appearance: none;
        }
        
        input[type="range"]::-webkit-slider-thumb {
            -webkit-appearance: none;
            appearance: none;
            width: 24px;
            height: 24px;
            border-radius: 50%;
            background: #667eea;
            cursor: pointer;
            transition: background 0.3s;
        }
        
        input[type="range"]::-webkit-slider-thumb:hover {
            background: #5568d3;
        }
        
        input[type="range"]::-moz-range-thumb {
            width: 24px;
            height: 24px;
            border-radius: 50%;
            background: #667eea;
            cursor: pointer;
            border: none;
        }
        
        .slider-value {
            text-align: center;
            font-size: 24px;
            font-weight: bold;
            color: #667eea;
            margin-top: 10px;
        }
        
        .slider-labels {
            display: flex;
            justify-content: space-between;
            font-size: 12px;
            color: #666;
            margin-top: 5px;
        }
        
        .button-group {
            margin-top: 30px;
        }
        
        button {
            width: 100%;
            padding: 16px;
            font-size: 18px;
            font-weight: bold;
            border: none;
            border-radius: 10px;
            cursor: pointer;
            transition: all 0.3s;
            text-transform: uppercase;
        }
        
        #startStopBtn {
            background: #2ecc71;
            color: white;
        }
        
        #startStopBtn:hover {
            background: #27ae60;
            transform: translateY(-2px);
            box-shadow: 0 5px 15px rgba(46, 204, 113, 0.4);
        }
        
        #startStopBtn.active {
            background: #e74c3c;
        }
        
        #startStopBtn.active:hover {
            background: #c0392b;
            box-shadow: 0 5px 15px rgba(231, 76, 60, 0.4);
        }
        
        .status {
            text-align: center;
            margin-top: 20px;
            padding: 15px;
            border-radius: 10px;
            font-weight: 600;
            display: none;
        }
        
        .status.inactive {
            background: #ecf0f1;
            color: #7f8c8d;
            display: block;
        }
        
        .status.active {
            background: #d5f4e6;
            color: #27ae60;
            display: block;
        }
        
        @media (max-width: 480px) {
            .container {
                padding: 20px;
            }
            
            h1 {
                font-size: 24px;
            }
        }
    </style>
</head>
<body>
    <div class="container">
        <h1>🌟 Управление массажёром</h1>
        
        <div class="form-group">
            <label for="weight">Вес (кг)</label>
            <input type="number" id="weight" placeholder="Введите ваш вес" min="30" max="200">
        </div>
        
        <div class="form-group">
            <label for="height">Рост (см)</label>
            <input type="number" id="height" placeholder="Введите ваш рост" min="100" max="250">
        </div>
        
        <div class="slider-group">
            <label for="pressure">Сила нажатия</label>
            <input type="range" id="pressure" min="1" max="10" value="5">
        </div>
        
        <div class="button-group">
            <button type='button' id="startStopBtn">Начать массаж</button>
        </div>
        
        <div class="status inactive" id="status">Массажёр неактивен</div>
    </div>

    <script>

      

        var Socket;
        
        const pressureSlider = document.getElementById('pressure');
        const pressureValue = document.createElement('div');

        let isActive = false;
        document.getElementById('startStopBtn').addEventListener('click', toggleMassage);

        function init() {
        // Экземпляр вебсокета ссылается на 81 порт.
        Socket = new WebSocket('ws://' + window.location.hostname + ':81/');
        // При приёме сообщения сокетом вызываем функцию ответного вызова.
      }

        pressureSlider.addEventListener('input', function() {
            pressureValue.textContent = this.value;
            var msg = {type: 'stre', value: this.value};
            Socket.send(JSON.stringify(msg));

        });

        function toggleMassage() {
            if (!isActive) {
                startMassage();
            } else {
                stopMassage();
            }
        }

        function startMassage() {
            isActive = true;
            var msg = {type: 'startM', value: {weight1: document.getElementById('weight').value, height1:  document.getElementById('height').value}};
			Socket.send(JSON.stringify(msg));
            document.getElementById('status').innerHTML = 'Массажёр активен';
            document.getElementById('status').className = 'status active'
        }
        
        function stopMassage() {
            isActive = false;
            var msg = {type: 'stopM'};
			Socket.send(JSON.stringify(msg));
            document.getElementById('status').innerHTML = 'Массажёр не активен';
            document.getElementById('status').className = 'status inactive'
        }
    window.onload = function(event) {
      init();}
    </script>
</body>
</html>
)=====";
return html;
}