import './Box.css'
import { motion } from 'framer-motion'
const Box = ({value,layout}) => {
    if(layout){
        return <motion.div className='box' layoutId={`box-${value}`} key={`b-${value}`}
        layout
        transition={{
        type: "tween",
        duration: 1,
        ease: "easeInOut" // other options: "easeIn", "easeOut", "linear"
        }}
         >
            <p>{value}</p>
        </motion.div>
    }else{
        return <div className='box' >
            <p>{value}</p>
        </div>
    }
}

export default Box