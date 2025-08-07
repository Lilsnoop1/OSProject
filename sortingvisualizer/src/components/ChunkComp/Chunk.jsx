import Box from "../BoxComp/Box";
import { useLayoutEffect, useState, useRef } from "react";
import './Chunk.css';
import {motion} from "framer-motion"

const Chunk = ({chunk,animate,i,layoutShare,merged,targetRef}) => {
    const [targetPosition, setTargetPosition] = useState(null);
    const chunkRef = useRef(null);
    
    useLayoutEffect(() => {
        if (targetRef?.current && merged && chunkRef.current) {
            const targetRect = targetRef.current.getBoundingClientRect();
            const chunkRect = chunkRef.current.getBoundingClientRect();
            
            // Calculate the relative movement needed
            const deltaX = targetRect.left - chunkRect.left +20;
            // Adjust for the removed label height and additional offset (240px total)
            const deltaY = targetRect.top - chunkRect.top - 120;
            
            setTargetPosition({
                x: deltaX,
                y: deltaY
            });
            console.log("Target movement calculated:", { deltaX, deltaY });
        } else {
            setTargetPosition(null);
        }
    }, [targetRef, merged]);

    return <motion.div 
        ref={chunkRef}
        className="chunk_holder"
        initial={{ y: 0, x: 0, scale: 1 }}
        animate={{ 
            y: merged && targetPosition ? targetPosition.y : (animate ? 50 : 0),
            x: merged && targetPosition ? targetPosition.x : 0,
            scale: merged && targetPosition ? 1.2 : 1
        }}
        transition={{ 
            duration: merged ? 1.2 : 0.5,
            ease: "easeInOut"
        }}
        style={{
            position: 'relative',
            zIndex: merged && targetPosition ? 1000 : 1
        }}
    >  
        <div className="chunk">
            {chunk?chunk.map((val,index)=>{
                return <Box value={val} key={layoutShare?`usbox-${val}`:`sbox-${val}`} layout={layoutShare}/>
            }):null}
        </div>
        {i && !(merged && targetPosition) ? <label className="sorter-label">Sorter Thread {i}</label> : null}
    </motion.div>
}

export default Chunk