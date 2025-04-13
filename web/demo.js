const canvas = document.getElementById('mycanvas');
const ctx = canvas.getContext('2d');



function loadImages(callback) {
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


function draw_game(g, ctx, nb_rows, nb_cols, cellSize,images) {
    const pieces = Array(nb_rows).fill().map(() => Array(nb_cols).fill(null));
    for(var i = 0; i < nb_rows; i++){
        for(var j = 0; j < nb_cols; j++){
            var s = Module._get_piece_shape(g, i, j);
            if (s == 1){
                pieces[i][j] = 'endpoint';
            }
            else  if (s == 2){
                pieces[i][j] = 'segment';
            }
            else  if (s == 3){
                pieces[i][j] = 'corner';
            }
            else  if (s == 4){
                pieces[i][j] = 'tee';
            }
            else  if (s == 5){
                pieces[i][j] = 'cross';
            }
        }
    }
    ctx.clearRect(0, 0, canvas.width, canvas.height);

    for (let row = 0; row < nb_rows; row++) {
        for (let col = 0; col < nb_cols; col++) {
            ctx.fillStyle = (row + col) % 2 === 0 ? '#f0d9b5' : '#b58863';
            ctx.fillRect(col * cellSize, row * cellSize, cellSize, cellSize);

            const piece = pieces[row][col];
            if (piece && images[piece]) {
                ctx.drawImage(images[piece], col * cellSize, row * cellSize, cellSize, cellSize);
            }
        }
    }
}


function start() {
    var g = Module._new_default();
    var nb_rows = Module._nb_rows(g);
    var nb_cols = Module._nb_cols(g);
    const cellSize = canvas.width / nb_cols;
  
    loadImages(images => {
        draw_game(g, ctx, nb_rows, nb_cols, cellSize, images);

    });
}


window.onload = () => {
    Module.onRuntimeInitialized = () => {
        start();
    };
};