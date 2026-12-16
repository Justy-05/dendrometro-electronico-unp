%% Dendrometro | analisis de datos experimentales recuperados
% Compatible con MATLAB R2021a. No requiere Statistics Toolbox.
% Las 20 muestras individuales por punto final NO estan disponibles.
% SD_ratio se conserva del resumen experimental; no se reconstruyen muestras.
clear; close all; clc;
base=fileparts(fileparts(mfilename('fullpath')));
out=fullfile(base,'figuras'); if ~exist(out,'dir'), mkdir(out); end
set(groot,'defaultFigureVisible','off','defaultAxesFontSize',11);
set(groot,'defaultAxesFontName','Arial','defaultTextFontName','Arial');
P=readtable(fullfile(base,'datos','prueba1_model404.csv'));
C=readtable(fullfile(base,'datos','calibracion_final.csv'));
T=readtable(fullfile(base,'datos','ensayo_termico_completo.csv'));

%% 1 Verificacion electrica inicial sin referencia mecanica independiente
g=findgroups(P.punto); puntos=splitapply(@mean,P.punto,g);
vc=splitapply(@mean,P.Vcursor_V,g); vm=splitapply(@mean,P.VMCP_V,g);
vf=splitapply(@mean,P.Vfil_V,g); ve=splitapply(@mean,P.Vexc_V,g);
f=figure('Position',[100 100 1100 430]);
tiledlayout(1,2,'Padding','compact','TileSpacing','compact');
nexttile; plot(puntos,vc,'o-',puntos,vm,'s--',puntos,vf,'d:','LineWidth',1.4);
grid on; xlabel('Punto manual de extendido a retraido'); ylabel('Tension (V)');
title('Verificacion inicial del Model 404'); legend('Cursor','MCP6002','Filtro','Location','southwest');
nexttile; rd=P.Vcursor_V./P.Vexc_V;
scatter(P.punto,rd,20,'filled'); grid on; xlabel('Punto manual'); ylabel('Vcursor / Vexc');
title('Respuesta electrica monotona'); guardar(f,out,'01_verificacion_inicial');
S=table(puntos,vc,vm,vf,ve,'VariableNames',{'punto','Vcursor_V','VMCP_V','Vfil_V','Vexc_V'});
writetable(S,fullfile(base,'datos','resumen_prueba1.csv'));

%% 2 Ajuste final diametro frente a razon de tensiones
p=polyfit(C.Ratio,C.Dref_mm,1); D=polyval(p,C.Ratio);
e=D-C.Dref_mm; span=max(C.Dref_mm)-min(C.Dref_mm);
R2=1-sum(e.^2)/sum((C.Dref_mm-mean(C.Dref_mm)).^2);
MAE=mean(abs(e)); RMSE=sqrt(mean(e.^2)); Emax=max(abs(e));
A=C(strcmp(C.sentido,'A'),:); B=C(strcmp(C.sentido,'D'),:);
A=sortrows(A,'Dref_mm'); B=sortrows(B,'Dref_mm');
assert(isequal(A.Dref_mm,B.Dref_mm),'Referencias ASC y DESC distintas');
h=abs(p(1)*(A.Ratio-B.Ratio)); sd_um=abs(p(1))*C.SD_ratio*1000;
q=polyfit(C.Dref_mm,C.Ratio,1); v=polyfit(C.Dref_mm,C.Vdirect_V,1);
f=figure('Position',[100 100 1000 440]);
plot(A.Ratio,A.Dref_mm,'o',B.Ratio,B.Dref_mm,'s','MarkerSize',7,'LineWidth',1.3); hold on;
rr=linspace(min(C.Ratio),max(C.Ratio),150); plot(rr,polyval(p,rr),'k-','LineWidth',1.4);
grid on; xlabel('Ratio = A2/A1'); ylabel('Diametro de referencia (mm)');
title(sprintf('D = %.6f %+.6f Ratio | R^2 = %.6f',p(2),p(1),R2));
legend('Ascendente','Descendente','Ajuste lineal','Location','southwest'); guardar(f,out,'02_calibracion_final');
f=figure('Position',[100 100 1000 430]);
tiledlayout(1,2,'Padding','compact');
nexttile; plot(C.Dref_mm(strcmp(C.sentido,'A')),e(strcmp(C.sentido,'A'))*1000,'o-'); hold on;
plot(C.Dref_mm(strcmp(C.sentido,'D')),e(strcmp(C.sentido,'D'))*1000,'s-'); yline(0,'k:');
grid on; xlabel('Referencia (mm)'); ylabel('D ajustado - D referencia (um)'); title('Residuos del ajuste'); legend('ASC','DESC','Location','best');
nexttile; plot(C.Dref_mm,100*e/span,'o'); yline(0,'k:'); grid on;
xlabel('Referencia (mm)'); ylabel('Residuo (% del intervalo calibrado)'); title('Desviacion respecto de la recta');
guardar(f,out,'03_error_y_linealidad');

%% 3 Histeresis observada y repetibilidad de corto plazo
f=figure('Position',[100 100 1000 430]);
tiledlayout(1,2,'Padding','compact');
nexttile; plot(A.Dref_mm,polyval(p,A.Ratio),'o-',B.Dref_mm,polyval(p,B.Ratio),'s-','LineWidth',1.3);
grid on; xlabel('Referencia (mm)'); ylabel('Diametro calculado (mm)'); title('Una subida y una bajada'); legend('ASC','DESC','Location','best');
nexttile; bar(A.Dref_mm,h*1000); grid on; xlabel('Referencia (mm)'); ylabel('Separacion ASC/DESC (um)'); title('Histeresis observada del conjunto');
guardar(f,out,'04_histeresis');
f=figure('Position',[100 100 1000 420]);
plot(A.Dref_mm,abs(p(1))*A.SD_ratio*1000,'o-',B.Dref_mm,abs(p(1))*B.SD_ratio*1000,'s-','LineWidth',1.3);
grid on; xlabel('Referencia (mm)'); ylabel('Desviacion estandar equivalente (um)');
title('Repetibilidad de lectura de corto plazo | 20 lecturas declaradas por punto');
legend('ASC','DESC','Location','best'); guardar(f,out,'05_repetibilidad_lectura');

%% 4 Sensibilidad electrica y coeficiente de conversion
f=figure('Position',[100 100 1100 430]);
tiledlayout(1,2,'Padding','compact'); dd=linspace(min(C.Dref_mm),max(C.Dref_mm),150);
nexttile; plot(C.Dref_mm,C.Ratio,'o'); hold on; plot(dd,polyval(q,dd),'k-'); grid on;
xlabel('Referencia (mm)'); ylabel('Ratio'); title(sprintf('Sensibilidad ajustada %.6f por mm',q(1)));
nexttile; plot(C.Dref_mm,C.Vdirect_V,'o'); hold on; plot(dd,polyval(v,dd),'k-'); grid on;
xlabel('Referencia (mm)'); ylabel('Vdirect (V)'); title(sprintf('Sensibilidad ajustada %.2f mV/mm',1000*v(1)));
guardar(f,out,'06_sensibilidad');

%% 5 Ensayo termico completo y tramo seleccionado
k=logical(T.usar_ajuste); U=T(k,:);
pt=polyfit(U.T_C,U.D_mm,1); et=U.D_mm-polyval(pt,U.T_C);
r2t=1-sum(et.^2)/sum((U.D_mm-mean(U.D_mm)).^2);
f=figure('Position',[100 100 1100 500]);
tiledlayout(2,1,'Padding','compact','TileSpacing','compact');
nexttile; plot(T.t_s/60,T.Vexc_V,'-','Color',[.5 .5 .5]); hold on;
plot(U.t_s/60,U.Vexc_V,'g.','MarkerSize',9); grid on; ylabel('Vexc (V)');
title('Registro completo | verde = muestras 133 a 170 usadas en el ajuste');
nexttile; plot(T.t_s/60,T.D_mm,'-','Color',[.5 .5 .5]); hold on; plot(U.t_s/60,U.D_mm,'g.','MarkerSize',9);
grid on; ylabel('Diametro aparente (mm)'); xlabel('Tiempo desde inicio (min)'); guardar(f,out,'07_termica_registro_completo');
f=figure('Position',[100 100 1100 430]);
tiledlayout(1,2,'Padding','compact');
nexttile; plot(U.t_s/60,(U.D_mm-mean(U.D_mm))*1000,'o-'); grid on;
xlabel('Tiempo (min)'); ylabel('D - media del tramo (um)'); title('Estabilidad del tramo seleccionado');
nexttile; scatter(U.T_C,(U.D_mm-mean(U.D_mm))*1000,24,U.t_s/60,'filled'); hold on;
tt=linspace(min(U.T_C),max(U.T_C),100); plot(tt,(polyval(pt,tt)-mean(U.D_mm))*1000,'k-');
grid on; xlabel('Temperatura estructural (C)'); ylabel('D - media del tramo (um)');
title(sprintf('Pendiente aparente %.3f um/C | R^2 = %.4f',1000*pt(1),r2t));
cb=colorbar; cb.Label.String='Tiempo (min)'; guardar(f,out,'08_termica_tramo_estable');

%% Resultados verificables para el manual
metricas={'intercepto_mm';'pendiente_mm_por_ratio';'R2';'MAE_mm';'RMSE_mm';'error_max_mm';'desviacion_max_pct_intervalo';'histeresis_max_mm';'histeresis_pct_intervalo';'SD_media_um';'SD_mediana_um';'SD_max_um';'sensibilidad_ratio_por_mm';'sensibilidad_mV_por_mm';'kT_aparente_um_C';'R2_termico';'termica_pp_um'};
valores=[p(2);p(1);R2;MAE;RMSE;Emax;100*Emax/span;max(h);100*max(h)/span;mean(sd_um);median(sd_um);max(sd_um);q(1);v(1)*1000;pt(1)*1000;r2t;(max(U.D_mm)-min(U.D_mm))*1000];
writetable(table(metricas,valores),fullfile(base,'datos','metricas_verificadas.csv'));
C.Dajustado_mm=D; C.residuo_mm=e; C.SD_equiv_um=sd_um;
writetable(C,fullfile(base,'datos','calibracion_resultados.csv'));
writetable(table(A.Dref_mm,h*1000,'VariableNames',{'Dref_mm','histeresis_um'}),fullfile(base,'datos','histeresis_resultados.csv'));
disp(table(metricas,valores));
assert(abs(p(2)-32.554035)<1e-5 && abs(p(1)+12.267597)<1e-5,'No coincide la ecuacion');
assert(height(P)==70 && height(C)==12 && height(T)==179 && height(U)==38,'Conteo inesperado');
fprintf('ANALISIS CORRECTO: 8 figuras PNG/PDF y tablas derivadas.\n');

function guardar(f,out,nombre)
exportgraphics(f,fullfile(out,[nombre '.png']),'Resolution',300);
exportgraphics(f,fullfile(out,[nombre '.pdf']),'ContentType','vector');
close(f);
end
