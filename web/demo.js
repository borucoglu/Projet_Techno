const canvas = document.getElementById('mycanvas');
const ctx = canvas.getContext('2d');



function init(callback) {
    const imagePaths = [
        { name: 'corner', src: 'images/corner.png' },
        { name: 'segment', src: 'images/segment.png' },
        { name: 'tee', src: 'images/tee.png' },
        { name: 'cross', src: 'images/cross.png' },
        { name: 'endpoint', src: 'images/endpoint.png' },
    ];

    const images = {};
    let loaded = 0;

    for (let i = 0; i < imagePaths.length; i++) {
        const img = imagePaths[i];
        const image = new Image();
        image.onload = () => {
            loaded++;
            if (loaded === imagePaths.length) {
                callback(images);
            }
        };
        image.src = img.src;
        images[img.name] = image;
    }
}


function render(g, ctx, nb_rows, nb_cols, cellSize,images) {
    ctx.clearRect(0, 0, canvas.width, canvas.height);

    for (let i = 0; i < nb_rows; i++) {
        for (let j = 0; j < nb_cols; j++) {

          if ((i + j) % 2 == 0){
            ctx.fillStyle = '#f0d9b5';
          }
          else {
            ctx.fillStyle = '#b58863';
          }
          ctx.fillRect(j * cellSize, i * cellSize, cellSize, cellSize);

          var s = Module._get_piece_shape(g, i, j);
          var o = Module._get_piece_orientation(g, i, j);
          var shape;

          if (s == 1){
            shape = 'endpoint';
          }
          else  if (s == 2){
            shape = 'segment';
          }
          else  if (s == 3){
            shape = 'corner';
          }
          else  if (s == 4){
            shape = 'tee';
          }
          else  if (s == 5){
            shape = 'cross';
          }


          var x = j * cellSize;
          var y = i * cellSize;
          var centerx = x + cellSize / 2;
          var centery = y + cellSize / 2;

          ctx.save();
          ctx.translate(centerx, centery);
          ctx.rotate((Math.PI / 2) * o);
          ctx.drawImage(images[shape], -cellSize / 2, -cellSize / 2, cellSize, cellSize);
          ctx.restore();
          
    
            
        }
      }
}

function process(canvas, g, ctx, nb_rows, nb_cols, cellSize, images){
    canvas.addEventListener('contextmenu', function(event) {
        event.preventDefault();
    });

    canvas.addEventListener('mousedown', function(event) {
        const rect = canvas.getBoundingClientRect();
        const x = event.clientX - rect.left;
        const y = event.clientY - rect.top;

        const col = Math.floor(x / cellSize);
        const row = Math.floor(y / cellSize);

        if (row >= 0 && row < nb_rows && col >= 0 && col < nb_cols) {
            if (event.button === 0) {
                Module._play_move(g, row, col, 1);
            } else if (event.button === 2) {
                Module._play_move(g, row, col, -1);
            }
            render(g, ctx, nb_rows, nb_cols, cellSize, images);
        }
    });

    document.querySelector('.shuffle').addEventListener('click', function() {
        for(var i = 0; i < nb_rows; i++){
            for(var j = 0; j < nb_cols; j++){
                var randomNumber = Math.floor(Math.random() * 100);
                Module._play_move(g, i, j, randomNumber);

            }
        }
        render(g, ctx, nb_rows, nb_cols, cellSize, images);
    });

    document.querySelector('.undo').addEventListener('click',function(){ 
        Module._undo(g);
        render(g,ctx,nb_rows,nb_cols,cellSize,images);
    })

    document.querySelector('.redo').addEventListener('click',function(){ 
        Module._redo(g);
        render(g,ctx,nb_rows,nb_cols,cellSize,images);
    })

    document.querySelector('.solve').addEventListener('click',function(){ 
        Module._solve(g);
        render(g,ctx,nb_rows,nb_cols,cellSize,images); 
    })

    
    document.querySelector('.random').addEventListener('click',function(){ 
        const columns = document.getElementById(".cols");
        if(columns === null) columns = 5;
        const rows = document.getElementById(".rows");
        if(rows === null) columns = 5;
        const wrap = document.getElementById(".wrapping");

        newg = Module.new_random( g, rows, columns, 1, 0, 0);
        render(newg,ctx,nb_rows,nb_cols,cellSize,images);
    })


 /*    document.querySelector('.random').addEventListener('click', function() {
        var randomrow = Math.floor(Math.random() * 20);
        var randomcol = Math.floor(Math.random() * 20);
        var randomwrap = Math.floor(Math.random());

        var g_random = Module._new_random(10, 10, randomwrap, 0, 0);
        render(g_random, ctx, nb_rows, nb_cols, cellSize, images);
    }); */

}


function start() {
    var g = Module._new_default();
    var nb_rows = Module._nb_rows(g);
    var nb_cols = Module._nb_cols(g);
    const cellSize = canvas.width / nb_cols;
  
    init(images => {
        render(g, ctx, nb_rows, nb_cols, cellSize, images);
        process(canvas, g, ctx, nb_rows, nb_cols, cellSize, images);
    });
}


window.onload = () => {
    Module.onRuntimeInitialized = () => {
        start();
    };
};