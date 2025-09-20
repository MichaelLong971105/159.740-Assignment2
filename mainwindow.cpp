#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "globalVariables.h"


//--------------------------------------

LetterStructure letters[20001];
LetterStructure testPattern;

bool patternsLoadedFromFile;
int MAX_EPOCHS;
double LEARNING_RATE;


///////////////////////////////////////////////////////

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //---------------------------------------
    //initialisation of global variables
    //
    LEARNING_RATE=0.2;
    patternsLoadedFromFile = false;
    MAX_EPOCHS = 50;

    bp = new Backpropagation;

    //---------------------------------------
    //initialise widgets

    ui->spinBox_training_Epochs->setValue(MAX_EPOCHS);
    ui->horizScrollBar_LearningRate->setValue(int(LEARNING_RATE*100));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_Read_File_clicked()
{
    qDebug() << "\nReading file...";
    QFile file("complete_data_set.txt");
    file.open(QIODevice::ReadOnly | QIODevice::Text);

    if(!file.exists()){
        patternsLoadedFromFile=false;
        qDebug() << "Data file does not exist!";
        return;
    }

    QTextStream in(&file);


    char t;
    char characterSymbol;
    QString line;


    QString lineOfData;
    QString msg;
    int i=0;
    int counter[OUTPUT_NEURONS];
    for (int i=0; i < OUTPUT_NEURONS; i++)
    {
        counter[i] = 0;
    }

    while(i < NUMBER_OF_PATTERNS){

        //e.g. T,2,8,3,5,1,8,13,0,6,6,10,8,0,8,0,8
        in >> characterSymbol >> t >> letters[i].f[0] >> t >>  letters[i].f[1] >> t >>  letters[i].f[2] >> t >>  letters[i].f[3] >> t >>  letters[i].f[4] >> t >>  letters[i].f[5] >> t >>  letters[i].f[6] >> t >>  letters[i].f[7] >> t >>  letters[i].f[8] >> t >>  letters[i].f[9] >> t >>  letters[i].f[10] >> t >>  letters[i].f[11] >> t >> letters[i].f[12] >> t >> letters[i].f[13] >> t >> letters[i].f[14] >> t >> letters[i].f[15];

        line = in.readLine();

//        qDebug() << "Data: Letter " << characterSymbol;

        // Assume uppercase letters only
        int symbolIndex;
        if ((characterSymbol >= 'A') && (characterSymbol <= 'Z'))
        {
            symbolIndex = characterSymbol - 'A';
            if (symbolIndex >= OUTPUT_NEURONS)
                symbolIndex = OUTPUT_NEURONS - 1;
            letters[i].symbol = static_cast<Symbol>(symbolIndex);
        }
        else
        {
            symbolIndex = OUTPUT_NEURONS - 1;
            letters[i].symbol = UNKNOWN;
        }

//        qDebug() << "symbolIndex =  " << symbolIndex;

        // Set all outputs to zero
        for (int j=0; j < OUTPUT_NEURONS; j++)
        {
            letters[i].outputs[j] = 0;
        }

        // Set the output we want to 1
        letters[i].outputs[symbolIndex] = 1;
        counter[symbolIndex]++;

        if( i == (NUMBER_OF_PATTERNS-1)) {
            msg.clear();
            for (int j=0; j < OUTPUT_NEURONS; j++)
            {
                if (j == OUTPUT_NEURONS - 1)
                {
                    //lineOfData.sprintf("Number of patterns for UNKNOWN Letters = %d\n", counter[j]);

                    lineOfData.clear();
                    QTextStream(&lineOfData) << "number of patterns for UNKNOWN Letters = " << counter[j] << Qt::endl;



                }
                else
                {
                    //lineOfData.sprintf("Number of patterns for Letter %c = %d\n", j + 'A', counter[j]);
                    lineOfData.clear();
                    QTextStream(&lineOfData) << "number of patterns for Letter " << j + 'A' << " = "  << counter[j] << Qt::endl;

                }
                msg.append(lineOfData);
            }
            ui->plainTextEdit_results->setPlainText(msg);
            qApp->processEvents();
        }

        i++;
    }

    msg.append("done.");

    ui->plainTextEdit_results->setPlainText(msg);
    qApp->processEvents();

    patternsLoadedFromFile=true;

}

void MainWindow::on_horizScrollBar_LearningRate_valueChanged(int value)
{
    ui->lcdNumber_LearningRate->setSegmentStyle(QLCDNumber::Filled);
    ui->lcdNumber_LearningRate->display(value/1000.0);
    LEARNING_RATE = value/1000.0;
}

QString generateLetter(int index) {
    if (index >= 0 && index < 26) {
        char letter = 'A' + index;
        return QString(1, letter); // Convert char to string
    } else {
        return "Invalid index"; // Return an error message for invalid indices
    }
}

void MainWindow::on_pushButton_Classify_Test_Pattern_clicked()
{

    char characterSymbol, t;
    QString *q;
    double* classificationResults;

    double* outputs;
    outputs = new double[OUTPUT_NEURONS];
    if(!outputs) {
        qDebug() << "memory allocation error.";
        exit(-1);
    }

    classificationResults = new double[OUTPUT_NEURONS];
    if(!classificationResults) {
        qDebug() << "memory allocation error.";
        exit(-1);
    }

    //QTextStream line;
    q = new QString(ui->plainTextEdit_Input_Pattern->toPlainText());

    QTextStream line(q);

    line >> characterSymbol >> t >> testPattern.f[0] >> t >>  testPattern.f[1] >> t >>  testPattern.f[2] >> t >>  testPattern.f[3] >> t >>  testPattern.f[4] >> t >>  testPattern.f[5] >> t >>  testPattern.f[6] >> t >>  testPattern.f[7] >> t >>  testPattern.f[8] >> t >>  testPattern.f[9] >> t >>  testPattern.f[10] >> t >>  testPattern.f[11] >> t >> testPattern.f[12] >> t >> testPattern.f[13] >> t >> testPattern.f[14] >> t >> testPattern.f[15];


    //---------------------------------
    // Assume uppercase letters only
    int symbolIndex;
    if ((characterSymbol >= 'A') && (characterSymbol <= 'Z'))
    {
        symbolIndex = characterSymbol - 'A';
        testPattern.symbol = static_cast<Symbol>(symbolIndex);
    }
    else
    {
        symbolIndex = OUTPUT_NEURONS - 1;
        testPattern.symbol = UNKNOWN;
    }

    // Set all outputs to zero
    for (int j=0; j < OUTPUT_NEURONS; j++)
    {
        testPattern.outputs[j] = 0;
    }

    // Set the output we want to 1
    testPattern.outputs[symbolIndex] = 1;


    //---------------------------------

    classificationResults = bp->testNetwork(testPattern);

    ui->lcdNumber_A->display(classificationResults[0]);
    ui->lcdNumber_B->display(classificationResults[1]);
    ui->lcdNumber_C->display(classificationResults[2]);
    ui->lcdNumber_D->display(classificationResults[3]);
    ui->lcdNumber_E->display(classificationResults[4]);
    ui->lcdNumber_F->display(classificationResults[5]);
    ui->lcdNumber_G->display(classificationResults[6]);
    ui->lcdNumber_H->display(classificationResults[7]);
    ui->lcdNumber_I->display(classificationResults[8]);
    ui->lcdNumber_J->display(classificationResults[9]);
    ui->lcdNumber_K->display(classificationResults[10]);
    ui->lcdNumber_L->display(classificationResults[11]);
    ui->lcdNumber_M->display(classificationResults[12]);
    ui->lcdNumber_N->display(classificationResults[13]);
    ui->lcdNumber_O->display(classificationResults[14]);
    ui->lcdNumber_P->display(classificationResults[15]);
    ui->lcdNumber_Q->display(classificationResults[16]);
    ui->lcdNumber_R->display(classificationResults[17]);
    ui->lcdNumber_S->display(classificationResults[18]);
    ui->lcdNumber_T->display(classificationResults[19]);
    ui->lcdNumber_U->display(classificationResults[20]);
    ui->lcdNumber_V->display(classificationResults[21]);
    ui->lcdNumber_W->display(classificationResults[22]);
    ui->lcdNumber_X->display(classificationResults[23]);
    ui->lcdNumber_Y->display(classificationResults[24]);
    ui->lcdNumber_Z->display(classificationResults[25]);


    //continue here...
    //...

//    ui->lcdNumber_unknown->display(classificationResults[2]); //not needed anymore


    //-----------------------------------------------------------
    for(int k=0; k < OUTPUT_NEURONS; k++){
       outputs[k] = testPattern.outputs[k];
    }
    //-----------------------------------------------------------



     qDebug() << "actual output = " << bp->action(classificationResults) << ", desired output = " << bp->action(outputs) ;

     QString desiredClass = generateLetter(bp->action(outputs));
     QString actualOutputClass = generateLetter(bp->action(classificationResults));


    if (bp->action(classificationResults) == bp->action(outputs)) {
        qDebug() << "correct classification.";
        ui->label_Classification->setText("Correct! desired class = " + desiredClass + ", actual output class = " + actualOutputClass);


    } else {
        qDebug() << "incorrect classification.";
        ui->label_Classification->setText("Wrong. desired class = " + desiredClass + ", actual output class = " + actualOutputClass);
    }


}

void MainWindow::on_pushButton_Train_Network_Max_Epochs_clicked()
{
    double SSE = 0.0;
    QString msg;

    if(!patternsLoadedFromFile) {
        msg.clear();
        msg.append("\nMissing training patterns.  Load data set first.\n");
        ui->plainTextEdit_results->setPlainText(msg);
        return;
    }

    MAX_EPOCHS = ui->spinBox_training_Epochs->value();
    QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));
    int e=0;
    for(int i=0; i < MAX_EPOCHS; i++){
      msg.clear();
      msg.append("\nTraining in progress...\n");

      SSE = bp->trainNetwork(); //trains for 1 epoch
      ui->lcdNumber_SSE->display(SSE);

      qApp->processEvents();

      update();
      e++;
//      qDebug() << "epoch: " << e << ", SSE = " << SSE;
      msg.append("\nEpoch=");
      msg.append(QString::number(e));
      ui->plainTextEdit_results->setPlainText(msg);

      if((i > 0) && ((i % 100) == 0)) {
         bp->saveWeights(ui->plainTextEdit_saveWeightsAs->toPlainText());

         ui->plainTextEdit_results->setPlainText("Weights saved into file.");
         qApp->processEvents();
      }

    }
    QApplication::restoreOverrideCursor();

}

void MainWindow::on_pushButton_Initialise_Network_clicked()
{
    bp->initialise();
}

void MainWindow::on_pushButton_Test_All_Patterns_clicked()
{
    char characterSymbol;

    double* classificationResults;
    double* outputs;
    int correctClassifications=0;

    classificationResults = new double[OUTPUT_NEURONS];
    outputs = new double[OUTPUT_NEURONS];

    for(int i=NUMBER_OF_TRAINING_PATTERNS; i < NUMBER_OF_PATTERNS; i++){

            characterSymbol = letters[i].symbol;
            for(int j=0; j < INPUT_NEURONS; j++){
                testPattern.f[j] = letters[i].f[j];
            }

            //This part could be implemented more concisely
            if(characterSymbol == LETTER_A){
                testPattern.symbol = LETTER_A;
                testPattern.outputs[0] = 1;
                testPattern.outputs[1] = 0;
                testPattern.outputs[2] = 0;

            } else if(characterSymbol == LETTER_B){
                testPattern.symbol = LETTER_B;
                testPattern.outputs[0] = 0;
                testPattern.outputs[1] = 1;
                testPattern.outputs[2] = 0;

            } else {
                testPattern.symbol = UNKNOWN;
                testPattern.outputs[0] = 0;
                testPattern.outputs[1] = 0;
                testPattern.outputs[2] = 1;
            }

            //---------------------------------
            classificationResults = bp->testNetwork(testPattern);

            for(int k=0; k < OUTPUT_NEURONS; k++){
               outputs[k] = testPattern.outputs[k];
            }

            if (bp->action(classificationResults) == bp->action(outputs)) {
                 correctClassifications++;
            }

        }


      qDebug() << "TEST SET: correctClassifications = " << correctClassifications;

      QString msg;

      msg.clear();
      QTextStream(&msg) << "TEST SET: correctClassifications = " << correctClassifications << "\n";


      ui->plainTextEdit_results->setPlainText(msg);


      double pgc = (double(correctClassifications)/4000.0)*100.0;
      ui->lcdNumber_percentageOfGoodClassification->display(pgc);
      qDebug() << "pgc = " << pgc << Qt::endl;


      qApp->processEvents();
      update();

}

void MainWindow::on_pushButton_Save_Weights_clicked()
{
    bp->saveWeights(ui->plainTextEdit_saveWeightsAs->toPlainText());

    QString msg;
    QString lineOfText;

    lineOfText = "weights saved to file: " + ui->plainTextEdit_saveWeightsAs->toPlainText();

    msg.append(lineOfText);

    ui->plainTextEdit_results->setPlainText(msg);

}

void MainWindow::on_pushButton_Load_Weights_clicked()
{
   bp->loadWeights(ui->plainTextEdit_fileNameLoadWeights->toPlainText());

   QString msg;

   msg.append("weights loaded.\n");

   ui->plainTextEdit_results->setPlainText(msg);


}

void MainWindow::on_pushButton_testNetOnTrainingSet_clicked()
{
    char characterSymbol;

    double* classificationResults;
    double* outputs;
    int correctClassifications=0;

    classificationResults = new double[OUTPUT_NEURONS];
    outputs = new double[OUTPUT_NEURONS];

    for(int i=0; i < NUMBER_OF_TRAINING_PATTERNS; i++){

            characterSymbol = letters[i].symbol;
            for(int j=0; j < INPUT_NEURONS; j++){
                testPattern.f[j] = letters[i].f[j];
            }

            //This part could be implemented more concisely

            if(characterSymbol == LETTER_A){
                testPattern.symbol = LETTER_A;
                testPattern.outputs[0] = 1;
                testPattern.outputs[1] = 0;
                testPattern.outputs[2] = 0;

            } else if(characterSymbol == LETTER_B){
                testPattern.symbol = LETTER_B;
                testPattern.outputs[0] = 0;
                testPattern.outputs[1] = 1;
                testPattern.outputs[2] = 0;

            } else {
                testPattern.symbol = UNKNOWN;
                testPattern.outputs[0] = 0;
                testPattern.outputs[1] = 0;
                testPattern.outputs[2] = 1;
            }

            //---------------------------------
            classificationResults = bp->testNetwork(testPattern);

            for(int k=0; k < OUTPUT_NEURONS; k++){
               outputs[k] = testPattern.outputs[k];
            }

            if (bp->action(classificationResults) == bp->action(outputs)) {
                 correctClassifications++;
            }

     }
     qDebug() << "TRAINING SET: correctClassifications = " << correctClassifications;
     QString msg;

     msg.clear();
     QTextStream(&msg) << "TRAINING SET: correctClassifications = " << correctClassifications << "\n";


     ui->plainTextEdit_results->setPlainText(msg);

     double pgc = (double(correctClassifications)/16000.0)*100.0;
     ui->lcdNumber_percentageOfGoodClassification->display(pgc);
     qDebug() << "pgc = " << pgc << Qt::endl;


     qApp->processEvents();
     update();

}

void MainWindow::on_horizScrollBar_LearningRate_actionTriggered(int action)
{
   if(action == 0){

   }
}
