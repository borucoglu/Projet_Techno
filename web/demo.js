const canvas = document.getElementById('mycanvas');
const ctx = canvas.getContext('2d');

let Event_get_listener = false;
let currentgame = null
const cellSize = 50;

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


function render(g, ctx, nb_rows, nb_cols, cellSize, images) {
    ctx.clearRect(0, 0, canvas.width, canvas.height);

    for (let i = 0; i < nb_rows; i++) {
        for (let j = 0; j < nb_cols; j++) {

            if ((i + j) % 2 == 0) {
                ctx.fillStyle = '#f0d9b5';
            }
            else {
                ctx.fillStyle = '#b58863';
            }
            ctx.fillRect(j * cellSize, i * cellSize, cellSize, cellSize);

            var s = Module._get_piece_shape(g, i, j);
            var o = Module._get_piece_orientation(g, i, j);
            var shape;

            if (s == 1) {
                shape = 'endpoint';
            }
            else if (s == 2) {
                shape = 'segment';
            }
            else if (s == 3) {
                shape = 'corner';
            }
            else if (s == 4) {
                shape = 'tee';
            }
            else if (s == 5) {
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

function process(canvas, ctx,cellSize, images) {
    if (Event_get_listener) return;
    Event_get_listener = true;

    canvas.addEventListener('contextmenu', function (event) {
        event.preventDefault();
    });
    

    canvas.addEventListener('mousedown', function (event) {
        const rect = canvas.getBoundingClientRect();
        const x = event.clientX - rect.left;
        const y = event.clientY - rect.top;

        const nb_rows = Module._nb_rows(currentgame);
        const nb_cols = Module._nb_cols(currentgame);

        const col = Math.floor(x / cellSize);
        const row = Math.floor(y / cellSize);

        if (row >= 0 && row < nb_rows && col >= 0 && col < nb_cols) {
            if (event.button === 0) {
                Module._play_move(currentgame, row, col, 1);
            } else if (event.button === 2) {
                Module._play_move(currentgame, row, col, -1);
            }
            render(currentgame, ctx,nb_rows,nb_cols,cellSize,images);
        }
    });


        document.querySelector('.shuffle').addEventListener('click', function () {
            Module._shuffle_orientation(currentgame);
            render(currentgame, ctx,Module._nb_rows(currentgame),Module._nb_cols(currentgame),cellSize,images);
        });

        document.querySelector('.undo').addEventListener('click', function () {
            Module._undo(currentgame);
            render(currentgame, ctx,Module._nb_rows(currentgame),Module._nb_cols(currentgame),cellSize,images);
        });

        document.querySelector('.redo').addEventListener('click', function () {
            Module._redo(currentgame);
            render(currentgame, ctx,Module._nb_rows(currentgame),Module._nb_cols(currentgame),cellSize,images);
        });

        document.querySelector('.solve').addEventListener('click', function () {
            Module._solve(currentgame);
            render(currentgame, ctx,Module._nb_rows(currentgame),Module._nb_cols(currentgame),cellSize,images);
        });


        document.querySelector('.random').addEventListener('click', function () {
            let columns = document.getElementById("cols").value; // a modifier pour limiter a 30 
            let rows = document.getElementById("rows").value;
            if (!columns) {
                columns = Math.floor(Math.random() * 30) + 1;
            }
            if (!rows) {
                rows = Math.floor(Math.random() * 30) + 1;
            }
            let wrapping = 0;
            if (document.getElementById("wrapping").checked) {
                wrapping = 1;
            }
        
            currentgame = Module._new_random(rows, columns, wrapping, 0, 0);
            canvas.width = columns * cellSize;
            canvas.height = rows * cellSize;
            Module._shuffle_orientation(currentgame);

            render(currentgame, ctx,rows,columns,cellSize,images);
        });

}


function start(g) {
    currentgame = g
    const nb_rows = Module._nb_rows(g);
    const nb_cols = Module._nb_cols(g);

    canvas.width = nb_cols * cellSize;
    canvas.height = nb_rows * cellSize;

    init(images => {
        render(currentgame, ctx, nb_rows, nb_cols, cellSize, images);
        process(canvas, ctx,cellSize, images);
    });
}


window.onload = () => {
    Module.onRuntimeInitialized = () => {
        const g = Module._new_default();
        start(g);
    };
};