import { useEffect, useState, useRef } from 'react'
import React from 'react';
import './App.css'
import Chunk from './components/ChunkComp/Chunk';
import { motion, LayoutGroup } from 'framer-motion';

function App() {
  const [data,setData] = useState();
  const [sorting,setSorting] = useState();
  const [merging,setMerging] = useState();
  const [moved,setMoved] = useState(false);
  const [mergeClick, setMergeClick] = useState(false);
  const [nextStep, setNextStep] = useState(false);
  const mergeRefs = useRef([]);

  // Create refs for merging divs - we need 2 refs per merging operation (A and B)
  const numMergingOperations = merging ? merging.length : 0;
  const totalRefsNeeded = numMergingOperations * 2;
  
  if (mergeRefs.current.length !== totalRefsNeeded) {
    mergeRefs.current = Array(totalRefsNeeded)
      .fill()
      .map(() => React.createRef());
  }

  useEffect(()=>{
    fetch("/data.json")
    .then((res)=>{
      if (!res.ok) {
          throw new Error('Failed to fetch JSON');
        }
        return res.json();
    })
    .then((json)=>setData(json))
    .catch((err) => console.error(err));
    fetch("/sorting.json")
    .then((res)=>{
      if (!res.ok) {
          throw new Error('Failed to fetch JSON');
        }
        return res.json();
    })
    .then((json)=>setSorting(json))
    .catch((err) => console.error(err));
    fetch("/merging.json")
    .then((res)=>{
      if (!res.ok) {
          throw new Error('Failed to fetch JSON');
        }
        return res.json();
    })
    .then((json)=>setMerging(json))
    .catch((err) => console.error(err));

  },[])

  function sort_clicked(){
    if(moved){
      setMoved(false);
    }else{
      setMoved(true);
    }
  }
  function merge_click(){
    if(mergeClick){
      setMergeClick(false);
    }else{
      setMergeClick(true);
    }
  }
  function reset(){
    setMoved(false);
    setMergeClick(false);
    setNextStep(false);
  }

  function Unsorted(){
    return <motion.div className='unsorted' style={{justifyContent:"space-around"}}
        layout
        initial={{y :0,opacity:0}}
        animate={{y: moved?20:0,opacity:moved?1:0}}
        transition={{ duration: 0.5 }}
      >
          {data?data.Data.map((val,index)=>{
          if(index%5==4){
            var arrayCut = data.Data.slice(index-4,index+1);
            return <Chunk chunk={arrayCut} key={`u-${index}`} animate={moved} i={((index-4)/5)+1} layoutShare={true}/>
          }else{
            return null;
          }
        }):null}
      </motion.div>
  }
  
  function Sorted(){
      return <motion.div className='unsorted' style={{justifyContent:"space-around"}}
        layout
        initial={{y:0,opacity:0}}
        animate={{y: moved?20:0,opacity:moved?1:0}}
        transition={{ duration: 0.5 }}
      >
          {sorting?sorting.map((val,index)=>{
            // Find which merging operation this chunk belongs to
            let mergeIndex = null;
            let chunkSource = null;

            if(merging){
                for (let i = 0; i < merging.length; i++) {
                const isA = JSON.stringify(merging[i].A) === JSON.stringify(val.Sorted_Chunk);
                const isB = JSON.stringify(merging[i].B) === JSON.stringify(val.Sorted_Chunk);

                if (isA) {
                  chunkSource = 'A';
                  mergeIndex = i;
                  break;
                }
                if (isB) {
                  chunkSource = 'B';
                  mergeIndex = i;
                  break;
                }
              }
            }
            
            // Assign ref based on merge operation and chunk source
            let targetRef = null;
            if (mergeIndex !== null && chunkSource) {
              const refIndex = mergeIndex * 2 + (chunkSource === 'A' ? 0 : 1);
              if (refIndex < mergeRefs.current.length) {
                targetRef = mergeRefs.current[refIndex];
              }
            }
            
            return <Chunk 
              chunk={val.Sorted_Chunk} 
              merged={mergeClick}
              targetRef={targetRef}
              key={`s-${index}`} 
              i={index+1} 
              animate={moved} 
              layoutShare={true}
            />
        }):null}
      </motion.div>
  }

  function MergingSection() {
    if (!merging || !mergeClick) return null;

    return (
      <motion.div 
        className="merging-section"
        initial={{ opacity: 0, y: 20 }}
        animate={{ opacity: 1, y: 0 }}
        transition={{ duration: 0.8, ease: "easeOut" }}
      >
        <h2 className="merging-title">
          Merging Process 
          {merging && <span className="operation-count">({merging.length} operations)</span>}
        </h2>
        <div className="merging-container">
          {merging?merging.map((mergeOp, index) => (
            <motion.div 
              key={`merge-${index}`}
              className="merge-operation"
              initial={{ opacity: 0, y: 20 }}
              animate={{ opacity: 1, y: 0 }}
              transition={{ duration: 0.5, delay: index * 0.2 }}
            >
              <h3 className="operation-title">Merge Operation {index + 1}</h3>
              
              <div className="merge-inputs">
                <div className="merge-array">
                  <h4>Array A</h4>
                  <div className={`array-display ${mergeClick ? 'animation-target' : ''}`} ref={mergeRefs.current[index * 2]}>
                    {mergeOp.A.map((val, i) => {
                      // Check if this array has a matching chunk animating to it
                      const hasMatchingChunk = sorting && sorting.some(chunk => 
                        JSON.stringify(chunk.Sorted_Chunk) === JSON.stringify(mergeOp.A)
                      );
                      
                      return !mergeClick || !hasMatchingChunk ? (
                        <div key={`a-${i}`} className="array-element">
                          {val}
                        </div>
                      ) : null;
                    })}
                  </div>
                </div>
                
                <div className="merge-array">
                  <h4>Array B</h4>
                  <div className={`array-display ${mergeClick ? 'animation-target' : ''}`} ref={mergeRefs.current[index * 2 + 1]}>
                    {mergeOp.B.map((val, i) => {
                      // Check if this array has a matching chunk animating to it
                      const hasMatchingChunk = sorting && sorting.some(chunk => 
                        JSON.stringify(chunk.Sorted_Chunk) === JSON.stringify(mergeOp.B)
                      );
                      
                      return !mergeClick || !hasMatchingChunk ? (
                        <div key={`b-${i}`} className="array-element">
                          {val}
                        </div>
                      ) : null;
                    })}
                  </div>
                </div>
              </div>
              
              <div className="thread-section">
                <h4 className="thread-section-title">Thread Processing</h4>
                <div className="threads-container">
                  <div className="thread">
                    <h5>Thread 1</h5>
                    <div className="thread-details">
                      <div className="thread-range">
                        <span>Range: {mergeOp.Thread_1.start_k} - {mergeOp.Thread_1.end_k}</span>
                      </div>
                      <div className="array-display thread-output">
                        {mergeOp.Thread_1.Partial_output.map((val, i) => (
                          <div key={`thread1-${i}`} className="array-element thread">
                            {val}
                          </div>
                        ))}
                      </div>
                    </div>
                  </div>
                  
                  <div className="thread">
                    <h5>Thread 2</h5>
                    <div className="thread-details">
                      <div className="thread-range">
                        <span>Range: {mergeOp.Thread_2.start_k} - {mergeOp.Thread_2.end_k}</span>
                      </div>
                      <div className="array-display thread-output">
                        {mergeOp.Thread_2.Partial_output.map((val, i) => (
                          <div key={`thread2-${i}`} className="array-element thread">
                            {val}
                          </div>
                        ))}
                      </div>
                    </div>
                  </div>
                </div>
              </div>
              
              <div className="merge-result">
                <h4>Final Merged Result</h4>
                <div className="array-display result">
                  {mergeOp.Final_Chunk.map((val, i) => (
                    <div key={`result-${i}`} className="array-element result">
                      {val}
                    </div>
                  ))}
                </div>
              </div>
            </motion.div>
          )):null}
        </div>
      </motion.div>
    );
  }

  return (
    <div className='main'>
    <div className='buttons_div'>
      <button className='button' onClick={reset} style={{backgroundColor:"#C71E1E",color:"white"}}>
        Reset
      </button>
      <button onClick={sort_clicked} className='button'>Show Chunks</button>
      <button onClick={()=>setNextStep(true)} className='button' style={moved?{display:"inline-block"}:{display:"none"}}>Sort</button>
      <button onClick={merge_click} className='button'>Merge</button>
    </div>
      <div className='title'>
        Sorting Visualiser
      </div>
      <div className='unsorted'>
          {data?data.Data.map((val,index)=>{
          if(index%5==4){
            var arrayCut = data.Data.slice(index-4,index+1);
            return <Chunk chunk={arrayCut} animate={false} layoutShare={false} key={`ui-${index}`}/>
          }else{
            return null;
          }
        }):null}
      </div>
      <LayoutGroup >
      {!nextStep? (
        <Unsorted/>
      ) : (
        <Sorted/>
      )}
    </LayoutGroup>
    
    <MergingSection />
        
    </div>
  )
}

export default App
