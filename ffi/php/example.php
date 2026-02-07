<?php
require_once __DIR__ . "/PdfCanvas.php";
$pdf = new PdfCanvas("example.pdf");

$pdf->beginPage(600, 400);

$pdf->setStrokeRGB(1, 0, 0);
$pdf->setLineWidth(3);

$pdf->moveTo(50, 50);
$pdf->lineTo(300, 300);

$pdf->stroke();

$pdf->endPage();
