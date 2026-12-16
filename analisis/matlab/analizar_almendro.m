%% Analiza exclusivamente mediciones reales agregadas por el usuario
clear; close all; clc;
base=fileparts(fileparts(mfilename('fullpath')));
archivo=fullfile(base,'datos','plantilla_almendro_sin_mediciones.csv');
C=readtable(archivo,'TextType','string');
if height(C)==0
    fprintf('SIN ENSAYO VEGETAL: plantilla vacia. No se generan resultados biologicos.\n');
    return;
end
C.fecha_hora=datetime(C.fecha_hora,'InputFormat','yyyy-MM-dd HH:mm:ss');
C=sortrows(C,'fecha_hora');
assert(all(isfinite(C.D_mm)) && all(~isnat(C.fecha_hora)),'Revisar datos y fechas');
assert(numel(unique(C.fecha_hora))==height(C),'Hay fechas duplicadas');
dias=unique(C.dia); f=figure('Position',[100 100 1100 480]);
tiledlayout(1,2,'Padding','compact');
nexttile; hold on;
for i=1:numel(dias)
    K=C(C.dia==dias(i),:);
    plot(K.fecha_hora,K.D_mm,'-','DisplayName',sprintf('Dia %d',dias(i)));
end
grid on; xlabel('Fecha y hora'); ylabel('Diametro (mm)'); title('Mediciones reales por sesion'); legend('Location','best');
nexttile; hold on;
for i=1:numel(dias)
    K=C(C.dia==dias(i),:);
    plot(minutes(K.fecha_hora-K.fecha_hora(1)),1000*(K.D_mm-K.D_mm(1)),'-','DisplayName',sprintf('Dia %d',dias(i)));
end
grid on; xlabel('Minutos de sesion'); ylabel('Cambio desde inicio de sesion (um)');
title('Cambios relativos sin unir intervalos no observados'); legend('Location','best');
exportgraphics(f,fullfile(base,'figuras','09_almendro_datos_reales.png'),'Resolution',300);
% No se atribuyen cambios exclusivamente al riego y no se interpolan dias.
