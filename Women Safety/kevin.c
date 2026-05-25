

void main()
{
    /* Place your initialization/startup code here (e.g. MyInst_Start()) */
    RF_TX_Start();
    Emergency_Button_Start();
    
    for(;;)
    {
        if(Emergency_Button_Read() == 0)
        {
            // Send signal to HT12A encoder
            HT12A_TE_Write(1);
            // Send data to RF transmitter
            RF_TX_Send(0x1234); // Example data
        }
        else
        {
            HT12A_TE_Write(0);
        }
    }
}