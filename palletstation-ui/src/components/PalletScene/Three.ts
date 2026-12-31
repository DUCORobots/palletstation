import * as THREE from 'three'
import {OrbitControls} from 'three/examples/jsm/controls/OrbitControls'
import {EffectComposer} from "three/examples/jsm/postprocessing/EffectComposer";
import {RenderPass} from "three/examples/jsm/postprocessing/RenderPass";
import {OutlinePass} from "three/examples/jsm/postprocessing/OutlinePass";
import {ShaderPass} from "three/examples/jsm/postprocessing/ShaderPass";
import {FXAAShader} from "three/examples/jsm/shaders/FXAAShader";

declare interface Options {
    width: number
    height: number
    meshes?: THREE.Object3D[]
    dom: HTMLElement

}

let composer:EffectComposer
let renderPass:RenderPass
let outlinePass:OutlinePass
let effectFXAA:ShaderPass

export class PalletScene extends THREE.EventDispatcher {
    options: Options
    scene!: THREE.Scene;
    camera!: THREE.PerspectiveCamera;
    renderer!: THREE.WebGLRenderer;
    controls!: OrbitControls;

    constructor(opt: Options) {
        super()
        this.options = opt
        this.init()

    }
    init() {
        this.scene = new THREE.Scene()
        this.scene.background = new THREE.Color(0xddeeee)
        this.camera = new THREE.PerspectiveCamera(60, this.options.width / this.options.height, 0.1, 3000)
        this.camera.position.set(200, 0, 800)
        this.camera.up.set(0, 0, 1)
        this.camera.lookAt(0, 0, 0)
        // this.camera.updateProjectionMatrix()
        this.renderer = new THREE.WebGLRenderer()
        this.renderer.setSize(this.options.width, this.options.height)
        this.options.meshes?.forEach(mesh => {
            this.scene.add(mesh)
        })
        this.controls = new OrbitControls(this.camera, this.options.dom)
        this.options.dom.appendChild(this.renderer.domElement)

        this.animation()
        this.handleHightLight()


    }
    handleHightLight = () => {
        const {renderer, scene, camera} = this
        composer = new EffectComposer(renderer)
        renderPass = new RenderPass(scene, camera)
        composer.addPass(renderPass)
        // 物体边缘发光通道
        outlinePass = new OutlinePass(new THREE.Vector2(400, 400), scene, camera, [])
        outlinePass.edgeStrength = 1.0 // 边框的亮度
        outlinePass.edgeGlow = 0 // 光晕[0,1]
        outlinePass.usePatternTexture = false // 是否使用父级的材质
        outlinePass.edgeThickness = 0.1 // 边框宽度
        outlinePass.downSampleRatio = 2 // 边框弯曲度
        outlinePass.pulsePeriod = 5 // 呼吸闪烁的速度
        outlinePass.visibleEdgeColor.set(128, 128, 255) // 呼吸显示的颜色
        outlinePass.hiddenEdgeColor = new THREE.Color(0, 0, 0) // 呼吸消失的颜色
        outlinePass.clear = true
        composer.addPass(outlinePass)
        effectFXAA = new ShaderPass(FXAAShader)
        effectFXAA.uniforms.resolution.value.set(1 / 400, 1 / 400)
        effectFXAA.renderToScreen = true
        composer.addPass(effectFXAA)
        this.options.dom?.addEventListener('mousemove',  (e) => {
            const rect = this.options.dom?.getBoundingClientRect() as DOMRect
            const x = (e.x - rect.left) / rect.width
            const y = (e.y - rect.top) / rect.height
            const mouse = new THREE.Vector2(x * 2 - 1, -y * 2 + 1)
            console.log(mouse);
            const raycaster = new THREE.Raycaster()
            raycaster.setFromCamera(mouse, camera)
            const interscets = raycaster.intersectObjects(scene.children, true)
            console.log(interscets);
            if (interscets.length) {
                const selectedObjects = interscets[0]
                outlinePass.selectedObjects = [selectedObjects.object]

            } else {
                // outlinePass.selectedObjects = []
            }
        })
    }
    animation = () => {
        const animation = this.animation
        requestAnimationFrame(animation)
        this.controls.update()
        this.render()
    }

    render() {
        //this.renderer.render(this.scene, this.camera)
        composer && composer.render()
    }

    setMeshes(list: THREE.Mesh[]) {
        this.options.meshes = list
        this.scene.clear()
        this.options.meshes.forEach(mesh => {
            this.scene.add(mesh)
        })
        this.scene.add(new THREE.AxesHelper(200))
        //this.scene.add(new THREE.ArrowHelper())
        this.dispatchEvent({type: 'update'})
    }

}
