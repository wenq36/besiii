#include "/afs/ihep.ac.cn/users/l/lizhj37/useful/boot.h"
int countLines(TString txt_name);

void draw_IO(int mass=0){

	TString txt_name = TString::Format("output/output_IO_%d.txt", mass);
	
	TCanvas *can = new TCanvas("can","can",800,600);
        can     -> SetFillColor(0);
        can     -> SetFrameFillColor(0);
        gStyle  -> SetPadColor(0);
        gStyle  -> SetCanvasColor(0);
        gStyle  -> SetOptStat(0);
        can     -> SetLeftMargin(0.16);
        can     -> SetTopMargin(0.1);
        can     -> SetRightMargin(0.1);
        can     -> SetBottomMargin(0.18);
        can     -> SetLogy(0);//1,0

	setStyle();

	const int N = countLines(txt_name);
	cout << "Num  of points: " << N << endl;

	double BF_input[N],BF_output[N],BFerr_output[N],Significance[N];
	double BFerr_input[N];	

	std::ifstream file(txt_name);
	std::string line;
	int i=0;
	double BF_3sigma = 0, BF_5sigma = 0;
	while (std::getline(file, line)) {
		std::stringstream ss(line);
		ss >> BF_input[i] >> BF_output[i] >> BFerr_output[i] >> Significance[i];
		BFerr_input[i] = 0.;
		cout << BF_input[i] << " " << BF_output[i] << " " << BFerr_output[i] << " "  << Significance[i] << endl;

		//find 3,5 sigma
//		if (BF_3sigma==0 && Significance[i]>3)	BF_3sigma = BF_input[i];
//		if (BF_5sigma==0 && Significance[i]>5)  BF_5sigma = BF_input[i];

		i++;
	}
	for (int i=0;i<N-1;i++){
                if (BF_3sigma==0 && Significance[i]>3 && Significance[i+1]>3)  BF_3sigma = BF_input[i];
                if (BF_5sigma==0 && Significance[i]>5 && Significance[i+1]>5)  BF_5sigma = BF_input[i];
        }

	//TGraph
	TGraphErrors *g = new TGraphErrors(N,BF_input,BF_output,BFerr_input,BFerr_output);
	g -> SetName("g");
	g -> GetXaxis() -> SetTitle(Form("Input BF"));
	g -> GetYaxis() -> SetTitle(Form("Output BF"));
        g -> GetYaxis() -> SetTitleOffset(1.2);
        g -> SetMarkerStyle(20);
        g -> SetMarkerSize(1);
        g -> SetMarkerColor(kBlack);

	can     -> cd();
	g -> Draw("AP");

	//linear line
	TLine* line0 = new TLine(0,0,1.1*BF_input[N-1],1.1*BF_input[N-1]);
	line0->SetLineColor(kBlack);
	line0->SetLineStyle(1);
	line0->SetLineWidth(3);
	line0->Draw();

/*
	//3,5 sigma line
	TH1* hist = g -> GetHistogram();
	double Max = hist -> GetMaximum();
	double Min = hist -> GetMinimum();
	
	TLine* line3 = new TLine(BF_3sigma,Min,BF_3sigma,Max);
	line3->SetLineColor(kGreen);
	line3->SetLineStyle(6);
	line3->SetLineWidth(3);
        line3->Draw();

	TLine* line5 = new TLine(BF_5sigma,Min,BF_5sigma,Max);
        line5->SetLineColor(kBlue);
	line5->SetLineStyle(4);
        line5->SetLineWidth(3);
        line5->Draw();
*/

    TPaveText *pt = nullptr;

    pt = new TPaveText(0.25, 0.85, 0.5, 0.75,"BRNDC");

    pt->SetBorderSize(0);
    pt->SetFillColor(10);
    pt->SetTextAlign(12);
    pt->SetTextColor(1);
    pt->SetTextSize(0.05);


      TString Par8 = Form("M_{#chi}: %d MeV",mass);
    TText *text;

        text = pt -> AddText(Par8);

    pt   -> Draw();


	//legend
	TLegend *legend = new TLegend(0.55,0.2,0.87,0.5,NULL,"brNDC");
	legend->AddEntry(g, "Observed IO","elp");
	legend->AddEntry(line0, "Expected IO","l");
	//legend->AddEntry(line3, "Significance > 3#sigma","l");
	//legend->AddEntry(line5, "Significance > 5#sigma","l");
	legend->SetFillColor(0);
        legend->SetTextSize(0.04);
        legend->SetBorderSize(0);
        legend->SetLineStyle(1);
        legend->SetLineWidth(1);
        legend->SetFillStyle(1001);
        legend->Draw();

/*
	//UL line
	double BF_UL = 4.3e-5;//wg------------
        TLine* line_UL = new TLine(BF_UL,Min,BF_UL,Max);
        line_UL->SetLineColor(kRed);
        line_UL->SetLineWidth(3);
        TBox* box_UL = new TBox(BF_UL,Min,1.1*BF_UL,Max);
        box_UL -> SetFillStyle(3354);
        box_UL -> SetLineColor(0);
        box_UL -> SetFillColor(kRed);
        TLegend *legend2 = new TLegend(0.42,0.77,0.72,0.87,NULL,"brNDC");
        legend2->AddEntry(line_UL, "UL from CocktailMC","l");
        legend2->SetFillColor(0);
        legend2->SetTextSize(0.04);
        legend2->SetBorderSize(0);
        legend2->SetLineStyle(1);
        legend2->SetLineWidth(1);
        legend2->SetFillStyle(1001);

        line_UL->Draw();
        box_UL -> Draw();
        legend2->Draw();
*/

	can -> Update();
        can -> SaveAs(Form("image/IO/IO_%d.pdf",mass));
        can -> SaveAs(Form("image/IO/IO_%d.png",mass));
        can -> SaveAs("xxx.png");

}

int countLines(TString txt_name){

	std::ifstream file(txt_name);
	if (!file.is_open()) {
		cout << "can not open txt file " << txt_name << endl;
		return -1;
	}

	int lineCount = 0;
	std::string line;
	while (std::getline(file, line)) {
		lineCount++;
	}
	file.close();
	return lineCount;

}
