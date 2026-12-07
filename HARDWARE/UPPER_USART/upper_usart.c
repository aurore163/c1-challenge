//
// Created by clover on 25-1-8.
//
#include "upper_usart.h"
#include "dma.h"
#include "usart.h"
#include "data.h"
#include "joystick_filter.h"
#include "math.h"
HostPC_Data Car_Data;
Car_order car_order;
S_curve_date S_angle;
extern USART_ST usart_st;


/******************************一二代qt********************************************/
int is_Data_correct(uint8_t* Rebuff) //判断数据是否正确 和 区分R1 R2
{
    Rebuff -= 17;  //移到首地址，此时数据包格式为:[(1)XX XX c XX XX XX XX] 一个数据数俩个字节 一共18个字节

    //DMA_Printf(USART1,"%c%c%c%c%c\n",Rebuff[0],Rebuff[1],Rebuff[2],Rebuff[3],Rebuff[17]);
    if((Rebuff[0]=='[') && (Rebuff[1]=='(') && (Rebuff[2]=='1') && (Rebuff[3]==')') && (Rebuff[17]==']'))
    {
        // DMA_Printf(USART1,"111\n");
        return R1;
    }
    Rebuff += 2;		//移到首地址，此时数据包格式为:[(2)XX XX c XX XX XX ]  一个数据数俩个字节	一共16个字节
    //DMA_Printf(USART1,"%c%c%c%c%c\n",Rebuff[0],Rebuff[1],Rebuff[2],Rebuff[3],Rebuff[15]);
    if((Rebuff[0]=='[') && (Rebuff[1]=='(') && (Rebuff[2]=='2') && (Rebuff[3]==')') && (Rebuff[15]==']'))
    {
        // DMA_Printf(USART1,"222\n");
        return R2;
    }
    else return 0 ;
}


void Qt_Data(uint8_t* Rebuff , HostPC_Data* car_data)
{

    switch(is_Data_correct(Rebuff))
    {
    case R1:
        {

            Rebuff -= 17;
            car_data->Car_Angle = (int)(Rebuff[4] | Rebuff[5]<<8 );
            car_data->Car_Speed = (int)(Rebuff[6] | Rebuff[7]<<8 );
            car_data->Car_Order = (char)Rebuff[8];  //'R' 'L'
            car_data->Car_Target_MapX = (int)(Rebuff[9]  | Rebuff[10]<<8 );
            car_data->Car_Target_MapY = (int)(Rebuff[11] | Rebuff[12]<<8 );
            car_data->Car_FriW1 = (int)(Rebuff[13] | Rebuff[14]<<8 );
            car_data->Car_FriW2 = (int)(Rebuff[15] | Rebuff[16]<<8 );
            if(car_data->Car_Angle == 65535) car_data->Car_Angle = -1;  //处理特殊情况:停止
            // for(int i=0;i<18;i++)
            // {
            //     SendBuff4[i]=Rebuff[i];
            // }
            // USART4_Transmit_DMA(18);
            // DMA_Printf(UART4,"666\r\n");
            DMA_Printf(UART4,"%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c",Rebuff[0],Rebuff[1],Rebuff[2],Rebuff[3],Rebuff[4],Rebuff[5],Rebuff[6],Rebuff[7],Rebuff[8],Rebuff[9],Rebuff[10],Rebuff[11],Rebuff[12],Rebuff[13],Rebuff[14],Rebuff[15],Rebuff[16],Rebuff[17]);
            break;
        }
    case R2:
        {
            Rebuff -= 15;
            car_data->Car_Angle = (int)(Rebuff[4] | Rebuff[5]<<8);
            car_data->Car_Speed = (int)(Rebuff[6] | Rebuff[7]<<8);
            car_data->Car_Order = (char) Rebuff[8];
            car_data->Car_Target_MapX = (int)(Rebuff[9]  | Rebuff[10]<<8);
            car_data->Car_Target_MapY = (int)(Rebuff[11] | Rebuff[12]<<8);
            car_data->Car_Spring = (int)((int8_t)Rebuff[13] | (int8_t)Rebuff[14]<<8);  //处理特殊情况
            if(car_data->Car_Angle == 65535) car_data->Car_Angle = -1;  //处理特殊情况:停止
            break;
        }

    default:
        {
            // DMA_Printf(USART1,"error\r\n");
            break;
        }
    }

}

/******************************一二代qt********************************************/

/******************************三代qt********************************************/
int Data3_correct(volatile uint8_t* Rebuff) //判断数据是否正确
{
    Rebuff -= 12;  //移到首地址，此时数据包格式为:[XX XX c XX XX] 一个数据数俩个字节 一共11个字节

    if((Rebuff[0]=='[') && (Rebuff[12]==']'))
    {//此时数据包格式为:[XX XX c XX XX] 一个数据XX俩个字节 一共18个字节
        Rebuff[13] = '0';

        return 1;
    }
    else return 0 ;
}

void Qt3_Data(volatile uint8_t* Rebuff , HostPC_Data* car_data)
{
    switch(Data3_correct(Rebuff))
    {
    case 1:
        {
            Rebuff -= 12;
            car_data->Qt_Angle.byte[0]=Rebuff[1];//当前 Angle
            car_data->Qt_Angle.byte[1]=Rebuff[2];

            car_data->Qt_Speed.byte[0]=Rebuff[3];//当前 Speed
            car_data->Qt_Speed.byte[1]=Rebuff[4];

            car_data->Car_Order        =Rebuff[5];//当前 Order

            car_data->Qt_FriW1.byte[0]=Rebuff[6];//当前 FriW1
            car_data->Qt_FriW1.byte[1]=Rebuff[7];

            car_data->Qt_FriW2.byte[0]=Rebuff[8];//当前 FriW2
            car_data->Qt_FriW2.byte[1]=Rebuff[9];

            car_data->move=Rebuff[10];

            car_data->move2=Rebuff[11];
            if(car_data->Qt_Order != 0xff) car_data->Qt_Eff_Order = car_data->Qt_Order;

            // DMA_Printf(UART5,"ag:%d spd:%d ord:%c FW1:%d FW2:%d\r\n",
            // car_data->Qt_Angle.value, car_data->Qt_Speed.value, car_data->Car_Order,car_data->Qt_FriW1.value,car_data->Qt_FriW2.value);
            break;
        }
    default:
        {
            // DMA_Printf(UART5,"数据错误\r\n");
            break;
        }
    }
}

/******************************三代qt********************************************/





void Data_handle (void)
{
    Qt3_Data(usart3_end,&Car_Data);//4上层3
    //速度
    // car_order.car_speed=(float)Car_Data.Car_Speed/33.3;  // 3508
    // car_order.car_speed=(float)Car_Data.Car_Speed/16.650;
    if ((car_order.car_speed!=car_order.car_last_speed)&&car_order.car_angle!=180.0&&car_order.car_angle!=0.0) {
        car_order.afa= 0;
    }
    car_order.car_speed=(float)Car_Data.Qt_Speed.value/25.0;
    car_order.car_last_speed=car_order.car_speed;
    // if (Car_Data.Qt_Angle.value!=-1)
    // {
    //     car_order.car_angle=Car_Data.Qt_Angle.value;
    //
    // }


    //角度
    if(Car_Data.Qt_Angle.value!=-1)
    {
        if (fabsf(car_order.car_angle-Car_Data.Qt_Angle.value)==180)
        {
            car_order.afa= car_order.car_speed*20;
        }

        // car_order.car_speed=car_order.car_speed*cos(degrees_to_radians(fabsf(car_order.afa)));

        car_order.car_angle=Car_Data.Qt_Angle.value;

        // car_order.car_angle=filter_get_cutoff(&joystick_filter,Car_Data.Qt_Angle.value);

        car_order.Straight_last_flag=1;
        if (abs(car_order.car_angle-Car_Data.Qt_Angle.value)>30&&car_order.stop_flag==1)
        {

            car_order.angle_protect=1;
            // car_order.car_speed=car_order.car_speed/2;
            // car_order.car_last_angle=car_order.car_angle;
        }
        // else
        // {
        //     car_order.angle_protect=0;
        // }

        // if (car_order.angle_protect==1)
        // {
        //     car_order.car_speed= car_order.car_speed/3;
        // }


        // if (car_order.angle_protect!=1)
        // {
        //     car_order.car_angle=Car_Data.Car_Angle;
        // }
        // else
        // {
        //     car_order.car_angle=Car_Data.Car_Angle/2;
        // }
        // car_order.car_angle=Car_Data.Qt_Angle.value;
        car_order.turn_protect=1;
        car_order.car_flag=1;

        // if (car_order.angle_protect==1)
        // {
        //     car_order.car_angle=S_curve_get(&S_angle,car_order.car_last_angle ,car_order.car_angle);
        // }

    }
    else
    {
        car_order.angle_protect=0;
    }


    //转弯
    if(Car_Data.Car_Order=='R'||Car_Data.Car_Order=='L')
    {
        car_order.car_turn=1;
        // car_order.car_flag=1;
    }
    else car_order.car_turn=0;


    if(Car_Data.Qt_Angle.value==-1){car_order.car_flag=0;}

    //获取点位
    if(Car_Data.Car_Order=='1'||Car_Data.Car_Order=='2'||Car_Data.Car_Order=='3'||Car_Data.Car_Order=='4'||Car_Data.Car_Order=='5'||Car_Data.Car_Order=='6'||Car_Data.Car_Order=='7'||Car_Data.Car_Order=='8')
    {
        car_order.car_point=Car_Data.Car_Order-'0';
    }
    else{flag=0; car_order.car_point=0;carrun.move=0;}

    if (Car_Data.Car_Order=='y')
    {
        car_order.aim_basket=1;
    }else car_order.aim_basket=0;

    if (Car_Data.Car_Order=='b')
    {
        car_order.yun_basket=1;
    }

    if (Car_Data.move2=='B')
    {
        car_order.up_flag=1;
    }else if(Car_Data.move2=='A')
    {
        car_order.up_flag=0;
    }

    // if (Car_Data.Car_Order=='H')
    // {
    //     if (car_order.reset_flag!=1)
    //     {
    //         car_order.reset_flag=2;
    //     }
    //
    // }

    //原地转向
    if(car_order.car_turn==1)
    {
        if(Car_Data.Car_Order=='L')car_order.car_circlr=1;
        if(Car_Data.Car_Order=='R')car_order.car_circlr=2;
    }else
    {
        car_order.car_circlr=0;
    }
    //目标坐标
    // car_order.car_target_x=Car_Data.Car_Target_MapX;
    // car_order.car_target_y=Car_Data.Car_Target_MapY;

    // //点位
    // car_order.car_point=Car_Data.Car_Order-'0';


}

union floatTou8
{
    float Float;
    uint8_t Byte[4];
} data;


void data_up(void)
{
    uint8_t Rebuff[17];

    data.Float=usart_st.now_x;
    Rebuff[0] = '[';
    Rebuff[1] = data.Byte[0];
    Rebuff[2] = data.Byte[1];
    Rebuff[3] = data.Byte[2];
    Rebuff[4] = data.Byte[3];

    data.Float=usart_st.now_y;
    Rebuff[5] = data.Byte[0];
    Rebuff[6] = data.Byte[1];
    Rebuff[7] = data.Byte[2];
    Rebuff[8] = data.Byte[3];

    data.Float=usart_st.now_yaw;
    Rebuff[9] =  data.Byte[0];
    Rebuff[10] = data.Byte[1];
    Rebuff[11] = data.Byte[2];
    Rebuff[12] = data.Byte[3];

    Rebuff[13] = ']';

    for(int i=0;i<14;i++)
    {
        SendBuff4[i]=Rebuff[i];
       // DMA_Printf(UART4,"%c",Rebuff[i]);
    }

    USART4_Transmit_DMA(14);

}


// //获取上层数据
// void data_get(uint8_t* Rebuff)
// {
//     uint8_t i=17;
//     // DMA_Printf(UART4,"%c\r\n",*(Rebuff));
//     //*Rebuff = 0;
//       Rebuff -= 30;
//     if (Rebuff[0]=='['&& Rebuff[30]==']')
//     {
//
//          data.Byte[0]=Rebuff[i];
//          data.Byte[1]=Rebuff[i+1];
//          data.Byte[2]=Rebuff[i+2];
//          data.Byte[3]=Rebuff[i+3];
//
//          car_order.UpYaw=data.Float;
//          i=i+4;
//
//         data.Byte[0]=Rebuff[i];
//         data.Byte[1]=Rebuff[i+1];
//         data.Byte[2]=Rebuff[i+2];
//         data.Byte[3]=Rebuff[i+3];
//
//         car_order.UpHeight=data.Float;
//         i=i+4;
//
//         data.Byte[0]=Rebuff[i];
//         data.Byte[1]=Rebuff[i+1];
//         data.Byte[2]=Rebuff[i+2];
//         data.Byte[3]=Rebuff[i+3];
//
//         car_order.UpPitch=data.Float;
//         i=17;
//     }
//
//
// }
//获取上层数据
void data_get(volatile uint8_t* Rebuff)
{

    //*Rebuff = 0;
    Rebuff -= 5;
    // DMA_Printf(UART5,"%c%c%c%c%c%c\r\n",Rebuff[0],Rebuff[1],Rebuff[2],Rebuff[3],Rebuff[4],Rebuff[5]);
    if (Rebuff[0]=='['&& Rebuff[5]==']')
    {
        Car_Data.now_FriW1.byte[0]=Rebuff[1];
        Car_Data.now_FriW1.byte[1]=Rebuff[2];
        Car_Data.now_FriW2.byte[0]=Rebuff[3];
        Car_Data.now_FriW2.byte[1]=Rebuff[4];

    }


}



//数据发给qt
void Qt_data_up(void)
{

    // data_get(usart4_end);
    uint8_t Rebuff[31];

    data.Float=usart_st.now_x;
    Rebuff[0] = '[';
    Rebuff[1] = data.Byte[0];
    Rebuff[2] = data.Byte[1];
    Rebuff[3] = data.Byte[2];
    Rebuff[4] = data.Byte[3];

    data.Float=usart_st.now_y;
    Rebuff[5] = data.Byte[0];
    Rebuff[6] = data.Byte[1];
    Rebuff[7] = data.Byte[2];
    Rebuff[8] = data.Byte[3];

    data.Float=usart_st.now_yaw;
    Rebuff[9] =  data.Byte[0];
    Rebuff[10] = data.Byte[1];
    Rebuff[11] = data.Byte[2];
    Rebuff[12] = data.Byte[3];

    data.Float=distance_get();;
    Rebuff[13] = data.Byte[0];
    Rebuff[14] = data.Byte[1];
    Rebuff[15] = data.Byte[2];
    Rebuff[16] = data.Byte[3];


    //上层
    // data.Byte[0]=Rebuff[0];
    // data.Byte[1]=Rebuff[1];
    // data.Byte[2]=Rebuff[2];
    // data.Byte[3]=Rebuff[3];
    data.Float=carrun.car_vo;;
    Rebuff[17] = data.Byte[0];
    Rebuff[18] = data.Byte[1];
    Rebuff[19] = data.Byte[2];
    Rebuff[20] = data.Byte[3];

    data.Float=car_order.UpHeight;;
    Rebuff[21] = data.Byte[0];
    Rebuff[22] = data.Byte[1];
    Rebuff[23] = data.Byte[2];
    Rebuff[24] = data.Byte[3];



    Rebuff[25] = Car_Data.now_FriW1.byte[0];
    Rebuff[26] = Car_Data.now_FriW1.byte[1];
    Rebuff[27] = Car_Data.now_FriW2.byte[0];
    Rebuff[28] = Car_Data.now_FriW2.byte[1];

    // Rebuff[29] =Car_Data.Car_Order;

    Rebuff[29] = ']';

    for(int i=0;i<30;i++)
    {
        SendBuff3[i]=Rebuff[i];
        // DMA_Printf(UART4,"%c",Rebuff[i]);
    }

    USART3_Transmit_DMA(30);

}

void upper_data_up(void)
{
    uint8_t Rebuff[31];

    Rebuff[0] = '[';
    Rebuff[1] = Car_Data.Qt_FriW1.byte[0];
    Rebuff[2] = Car_Data.Qt_FriW1.byte[1];
    Rebuff[3] = Car_Data.Qt_FriW2.byte[0];
    Rebuff[4] = Car_Data.Qt_FriW2.byte[1];

    Rebuff[5] = Car_Data.Car_Order;

    Car_Data.Car_x.value=carrun.car_vo;
    Rebuff[6] =  Car_Data.Car_x.byte[0];
    Rebuff[7] =  Car_Data.Car_x.byte[1];
    Rebuff[8] =  Car_Data.Car_x.byte[2];
    Rebuff[9] =  Car_Data.Car_x.byte[3];

    Car_Data.Car_y.value=usart_st.now_y;
    Rebuff[10] = Car_Data.Car_y.byte[0];
    Rebuff[11] = Car_Data.Car_y.byte[1];
    Rebuff[12] = Car_Data.Car_y.byte[2];
    Rebuff[13] = Car_Data.Car_y.byte[3];

    Car_Data.Car_yaw.value=distance_get();
    Rebuff[14] = Car_Data.Car_yaw.byte[0];
    Rebuff[15] = Car_Data.Car_yaw.byte[1];
    Rebuff[16] = Car_Data.Car_yaw.byte[2];
    Rebuff[17] = Car_Data.Car_yaw.byte[3];

    Rebuff[18] = Car_Data.move;

    Rebuff[19] = ']';

    for(int i=0;i<20;i++)
    {
        SendBuff4[i]=Rebuff[i];
        // DMA_Printf(UART5,"%c",Rebuff[i]);
    }

    USART4_Transmit_DMA(20);

}
