import * as math from 'mathjs';
export default {
    // 加
    add(num1:number,num2:number){
        return math.add(math.bignumber(num1),math.bignumber(num2)).toNumber();
    },
    // 乘
    multiply(num1:number,num2:number){
        return math.multiply(math.bignumber(num1),math.bignumber(num2));
    },
    // 减
    subtract(num1:number,num2:number){
        return math.subtract(math.bignumber(num1),math.bignumber(num2)).toNumber();
    },
    // 除
    divide(num1:number,num2:number):math.MathType{
        return math.divide(math.bignumber(num1),math.bignumber(num2)) as number;
    },
    bigger(num1:number,num2:number) {
        return num1 > num2
    }
}
